
#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);

    SOCKET serversocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(5002);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serversocket, (sockaddr*)&server, sizeof(server));
    listen(serversocket, 1);

    cout << "Waiting for client...\n";
    SOCKET clientsocket = accept(serversocket, NULL, NULL);

    char ch;
    recv(clientsocket, &ch, 1, 0);
    int n = ch - '0';

    int expected = 0;

    for (int i = 1; i <= n; i++) {
        char seq, data;

        recv(clientsocket, &seq, 1, 0);
        recv(clientsocket, &data, 1, 0);

        if (seq - '0' == expected) {
            cout << "Received frame: " << data << endl;
            expected = 1 - expected;
        } else {
            cout << "Duplicate frame received\n";
        }

        send(clientsocket, &seq, 1, 0);
        cout << "ACK sent: " << seq << endl;
    }

    closesocket(clientsocket);
    closesocket(serversocket);
    WSACleanup();
    return 0;
}
