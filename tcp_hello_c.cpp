#include <iostream>
#include <winsock2.h>
#include <fstream>
#include <cstring>
using namespace std;

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s;

    s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    char msg[] = "Hello from Client";

    send(s, msg, strlen(msg) + 1, 0);

    ifstream file("input.txt");

    char data[100];

    while (file.read(data, sizeof(data)) || file.gcount() > 0) {
        send(s, data, file.gcount(), 0);
    }

    cout << "Message and file sent successfully!\n";

    file.close();
    closesocket(s);

    WSACleanup();

    return 0;
}