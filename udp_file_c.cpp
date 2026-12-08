#include <iostream>
#include <winsock2.h>
#include <fstream>
using namespace std;

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s;
    s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(8083);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    ifstream file("input.txt", ios::binary | ios::ate);

    long long filesize = file.tellg();
    file.seekg(0);

    sendto(s, (char*)&filesize, sizeof(filesize), 0,
           (sockaddr*)&server, sizeof(server));

    char data[1024];

    while (file.read(data, sizeof(data)) || file.gcount() > 0) {

        sendto(s, data, file.gcount(), 0,
               (sockaddr*)&server, sizeof(server));
    }

    cout << "File sent successfully!\n";

    file.close();
    closesocket(s);
    WSACleanup();

    return 0;
}