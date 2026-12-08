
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
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    cout << "Enter a character: ";
    char ch;
    cin >> ch;

    int value = (unsigned char)ch;
    string data = "";

    for (int i = 7; i >= 0; i--) {
        data += ((value >> i) & 1) + '0';
    }

    char code[13];

    for (int i = 1; i <= 12; i++) {
        code[i] = '0';
    }

    int pos[8] = {3, 5, 6, 7, 9, 10, 11, 12};

    for (int i = 0; i < 8; i++) {
        code[pos[i]] = data[i];
    }

    int parity[4] = {1, 2, 4, 8};

    for (int j = 0; j < 4; j++) {
        int p = parity[j];
        int count = 0;

        for (int i = 1; i <= 12; i++) {
            if ((i & p) != 0 && i != p) {
                if (code[i] == '1')
                    count++;
            }
        }

        code[p] = (count % 2) + '0';
    }

    string codeword = "";

    for (int i = 1; i <= 12; i++) {
        codeword += code[i];
    }

    cout << "Hamming Code: " << codeword << endl;

    int error;
    cout << "Enter error position (0 for no error, 1-12): ";
    cin >> error;

    if (error >= 1 && error <= 12) {
        if (codeword[error - 1] == '1')
            codeword[error - 1] = '0';
        else
            codeword[error - 1] = '1';
    }

    cout << "Code being sent: " << codeword << endl;

    connect(s, (sockaddr*)&server, sizeof(server));

    send(s, codeword.c_str(), 12, 0);

    cout << "Data sent successfully!" << endl;

    closesocket(s);
    WSACleanup();

    return 0;
}
