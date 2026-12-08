
#include <iostream>
#include <winsock2.h>
#include <windows.h>
using namespace std;

SOCKET clients[2];

DWORD WINAPI chat(LPVOID x) {

    int i = (int)(INT_PTR)x;

    char msg[100];

    while (true) {

        int n = recv(clients[i], msg, sizeof(msg), 0);

        if (n <= 0)
            break;

        send(clients[1-i], msg, n, 0);
    }

    return 0;
}

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET serversocket;

    serversocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(8084);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serversocket, (sockaddr*)&server, sizeof(server));

    listen(serversocket, 2);

    cout << "Waiting for clients...\n";

    clients[0] = accept(serversocket, NULL, NULL);
    cout << "Client 1 connected\n";

    clients[1] = accept(serversocket, NULL, NULL);
    cout << "Client 2 connected\n";

    HANDLE t1, t2;

    t1 = CreateThread(NULL, 0, chat, (LPVOID)0, 0, NULL);
    t2 = CreateThread(NULL, 0, chat, (LPVOID)1, 0, NULL);

    WaitForSingleObject(t1, INFINITE);
    WaitForSingleObject(t2, INFINITE);

    closesocket(clients[0]);
    closesocket(clients[1]);
    closesocket(serversocket);

    CloseHandle(t1);
    CloseHandle(t2);

    WSACleanup();

    return 0;
}
