
#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);

    SOCKET serversocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(5004);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serversocket, (sockaddr*)&server, sizeof(server));
    listen(serversocket, 1);

    cout << "Waiting for client...\n";
    SOCKET s = accept(serversocket, NULL, NULL);

    char ch;
    recv(s, &ch, 1, 0);
    int n = ch - '0';

    int received[10] = {0};
    int expected = 1;

    while (true) {
        recv(s, &ch, 1, 0);
        int count = ch - '0';

        if (count == 0)
            break;

        for (int i = 1; i <= count; i++) {
            recv(s, &ch, 1, 0);
            int frame = ch - '0';

            if (frame > 0 && frame <= n) {
                received[frame] = 1;
                cout << "Frame received: " << frame << endl;

                while (expected <= n && received[expected] == 1)
                    expected++;
            } else {
                cout << "Frame lost\n";
            }

            char ack = ch;
            send(s, &ack, 1, 0);
        }
    }

    closesocket(s);
    closesocket(serversocket);
    WSACleanup();
    return 0;
}
