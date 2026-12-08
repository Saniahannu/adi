#include <iostream>
#include <winsock2.h>
#include <fstream>
using namespace std;

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET serversocket;
    serversocket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server, client;
    int size = sizeof(client);

    server.sin_family = AF_INET;
    server.sin_port = htons(8083);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serversocket, (sockaddr*)&server, sizeof(server));

    cout << "Waiting for file...\n";

    long long filesize;

    recvfrom(serversocket, (char*)&filesize, sizeof(filesize), 0,
             (sockaddr*)&client, &size);

    ofstream file("received.txt", ios::binary);

    char data[1024];
    int n;
    long long total = 0;

    while (total < filesize) {

        n = recvfrom(serversocket, data, sizeof(data), 0,
                     (sockaddr*)&client, &size);

        file.write(data, n);
        total = total + n;
    }

    file.close();

    cout << "File received successfully!\n";

    closesocket(serversocket);
    WSACleanup();

    return 0;
}