
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET s;
    s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(5001);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    char ch;
    cout << "Enter a character: ";
    cin >> ch;

    int value = (unsigned char)ch;
    string data = "";

    for (int i = 7; i >= 0; i--) {
        data += ((value >> i) & 1) + '0';
    }

    string temp = data + "000";
    string generator = "1101";

    for (int i = 0; i <= 7; i++) {

        if (temp[i] == '1') {

            for (int j = 0; j < 4; j++) {

                if (temp[i + j] == generator[j])
                    temp[i + j] = '0';
                else
                    temp[i + j] = '1';
            }
        }
    }

    string codeword = data + temp.substr(8, 3);

    cout << "CRC Code: " << codeword << endl;

    int error;
    cout << "Enter error position (0 for no error, 1-11): ";
    cin >> error;

    if (error >= 1 && error <= 11) {

        if (codeword[error - 1] == '1')
            codeword[error - 1] = '0';
        else
            codeword[error - 1] = '1';
    }

    cout << "Sending: " << codeword << endl;

    connect(s, (sockaddr*)&server, sizeof(server));

    send(s, codeword.c_str(), 11, 0);

    cout << "Data sent successfully!" << endl;

    closesocket(s);
    WSACleanup();

    return 0;
}
