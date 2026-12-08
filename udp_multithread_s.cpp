
#include <iostream>
#include <winsock2.h>
#include <windows.h>
using namespace std;

SOCKET serversocket;
sockaddr_in clients[2];
int count = 0;

DWORD WINAPI chat(LPVOID x) {

    char msg[100];
    sockaddr_in sender;
    int len = sizeof(sender);

    while (true) {

        int n = recvfrom(serversocket, msg, sizeof(msg), 0,
                         (sockaddr*)&sender, &len);

        if (n <= 0)
            continue;

        if (sender.sin_port == clients[0].sin_port)
            sendto(serversocket, msg, n, 0,
                   (sockaddr*)&clients[1], sizeof(clients[1]));
        else
            sendto(serversocket, msg, n, 0,
                   (sockaddr*)&clients[0], sizeof(clients[0]));
    }

    return 0;
}

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    serversocket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(8085);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serversocket, (sockaddr*)&server, sizeof(server));

    cout << "Waiting for clients...\n";

    char msg[100];
    sockaddr_in sender;
    int len = sizeof(sender);

    while (count < 2) {

        int n = recvfrom(serversocket, msg, sizeof(msg), 0,
                         (sockaddr*)&sender, &len);

        clients[count] = sender;

        count++;

        cout << "Client connected\n";
    }

    HANDLE t;

    t = CreateThread(NULL, 0, chat, NULL, 0, NULL);

    WaitForSingleObject(t, INFINITE);

    closesocket(serversocket);
    CloseHandle(t);

    WSACleanup();

    return 0;
}
