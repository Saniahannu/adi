
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <cstring>
using namespace std;

SOCKET s;
sockaddr_in server;

DWORD WINAPI receive(LPVOID x) {

    char msg[100];
    int len = sizeof(server);

    while (true) {

        int n = recvfrom(s, msg, sizeof(msg), 0,
                         (sockaddr*)&server, &len);

        if (n > 0) {
            msg[n] = '\0';
            cout << "\nOther: " << msg << endl;
        }
    }

    return 0;
}

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    s = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8085);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    char msg[100];

    sendto(s, "Hello", 5, 0,
           (sockaddr*)&server, sizeof(server));

    cout << "Connected to chat!\n";

    HANDLE t;

    t = CreateThread(NULL, 0, receive, NULL, 0, NULL);

    while (true) {

        cin.getline(msg, 100);

        if (strcmp(msg, "exit") == 0)
            break;

        sendto(s, msg, strlen(msg), 0,
               (sockaddr*)&server, sizeof(server));
    }

    closesocket(s);

    WaitForSingleObject(t, 1000);
    CloseHandle(t);

    WSACleanup();

    return 0;
}
