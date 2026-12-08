#include <iostream>
#include <winsock2.h>
#include <fstream>
using namespace std;

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET serversocket, clientsocket;

    serversocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(8082);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serversocket, (sockaddr*)&server, sizeof(server));

    listen(serversocket, 1);

    cout << "Waiting for client...\n";

    clientsocket = accept(serversocket, NULL, NULL);

    ofstream file("received.mp4", ios::binary);

    char data[1024];
    int n;

    while ((n = recv(clientsocket, data, sizeof(data), 0)) > 0) {
        file.write(data, n);
    }

    file.close();

    cout << "Video received successfully!\n";

    closesocket(clientsocket);
    closesocket(serversocket);

    WSACleanup();

    return 0;
}