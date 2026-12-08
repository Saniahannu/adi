
#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serversocket;
    SOCKET clientsocket;

    serversocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serversocket, (sockaddr*)&server, sizeof(server));

    listen(serversocket, 1);

    cout << "Waiting for client..." << endl;

    clientsocket = accept(serversocket, NULL, NULL);

    char buffer[20];
    int total = 0;

    while (total < 12) {
        int n = recv(clientsocket, buffer + total, 12 - total, 0);
        if (n <= 0) break;
        total += n;
    }

    buffer[total] = '\0';

    if (total == 12) {
        cout << "\nReceived Code: " << buffer << endl;

        int error = 0;

        for (int i = 1; i <= 12; i++) {
            if (buffer[i - 1] == '1')
                error = error ^ i;
        }

        if (error != 0) {
            cout << "Error at position: " << error << endl;

            if (error <= 12) {
                if (buffer[error - 1] == '1')
                    buffer[error - 1] = '0';
                else
                    buffer[error - 1] = '1';
            }
        }
        else {
            cout << "No error found." << endl;
        }

        cout << "Corrected Code: " << buffer << endl;

        int pos[8] = {3, 5, 6, 7, 9, 10, 11, 12};
        int value = 0;

        for (int i = 0; i < 8; i++) {
            value = value * 2 + (buffer[pos[i] - 1] - '0');
        }

        cout << "Original Character: " << (char)value << endl;
    }

    closesocket(clientsocket);
    closesocket(serversocket);
    WSACleanup();

    return 0;
}
