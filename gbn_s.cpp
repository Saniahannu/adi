
#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serversocket, clientsocket;
    serversocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(5003);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serversocket, (sockaddr*)&server, sizeof(server));
    listen(serversocket, 1);

    cout << "Waiting for client..." << endl;

    clientsocket = accept(serversocket, NULL, NULL);

    int expected = 1;

    while (true) {

        char count;

        if (recv(clientsocket, &count, 1, 0) <= 0)
            break;

        int n = count - '0';

        if (n == 0)
            break;

        for (int i = 0; i < n; i++) {

            char frame;

            if (recv(clientsocket, &frame, 1, 0) <= 0)
                break;

            int f = frame - '0';

            if (f == expected) {
                cout << "Frame " << f << " received." << endl;
                expected++;
            }
            else {
                cout << "Frame " << f << " rejected." << endl;
            }
        }

        char ack = '0' + expected - 1;

        send(clientsocket, &ack, 1, 0);

        cout << "Cumulative ACK: " << ack << endl;
    }

    closesocket(clientsocket);
    closesocket(serversocket);
    WSACleanup();

    return 0;
}
