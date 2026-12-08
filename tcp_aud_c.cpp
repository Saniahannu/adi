#include <iostream>
#include <winsock2.h>
#include <fstream>
using namespace std;

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s;

    s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(8082);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    ifstream file("video.mp4", ios::binary);

    char data[1024];

    while (file.read(data, sizeof(data)) || file.gcount() > 0) {
        send(s, data, file.gcount(), 0);
    }

    cout << "Video sent successfully!\n";

    file.close();

    shutdown(s, SD_SEND);

    closesocket(s);

    WSACleanup();

    return 0;
}