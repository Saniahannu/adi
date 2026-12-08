
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <cstring>
using namespace std;

SOCKET s;

DWORD WINAPI receive(LPVOID x) {

    char msg[100];

    while (true) {

        int n = recv(s, msg, sizeof(msg), 0);

        if (n <= 0)
            break;

        msg[n] = '\0';

        cout << "\nOther: " << msg << endl;
    }

    return 0;
}

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(8084);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    cout << "Connected to chat!\n";

    HANDLE t;

    t = CreateThread(NULL, 0, receive, NULL, 0, NULL);

    char msg[100];

    while (true) {

        cin.getline(msg, 100);

        if (strcmp(msg, "exit") == 0)
            break;

        send(s, msg, strlen(msg), 0);
    }

    shutdown(s, SD_BOTH);

    WaitForSingleObject(t, INFINITE);

    closesocket(s);
    CloseHandle(t);

    WSACleanup();

    return 0;
}
