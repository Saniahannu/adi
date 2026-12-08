
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serversocket, clientsocket;

    serversocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(5001);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serversocket, (sockaddr*)&server, sizeof(server));

    listen(serversocket, 1);

    cout << "Waiting for client..." << endl;

    clientsocket = accept(serversocket, NULL, NULL);

    char buffer[20];
    int total = 0;

    while (total < 11) {

        int n = recv(clientsocket, buffer + total, 11 - total, 0);

        if (n <= 0)
            break;

        total += n;
    }

    buffer[total] = '\0';

    if (total == 11) {

        string codeword = buffer;

        cout << "Received Code: " << codeword << endl;

        string temp = codeword;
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

        string remainder = temp.substr(8, 3);

        cout << "CRC Remainder: " << remainder << endl;

        if (remainder == "000")
            cout << "No error detected." << endl;
        else
            cout << "Error detected!" << endl;
    }

    closesocket(clientsocket);
    closesocket(serversocket);
    WSACleanup();

    return 0;
}
