
#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(5004);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    int n, window, lost;

    cout << "Enter total frames: ";
    cin >> n;

    cout << "Enter window size: ";
    cin >> window;

    cout << "Enter lost frame (0 for none): ";
    cin >> lost;

    char ch = '0' + n;
    send(s, &ch, 1, 0);

    int base = 1;
    bool lossDone = false;

    while (base <= n) {
        int count = min(window, n - base + 1);

        ch = '0' + count;
        send(s, &ch, 1, 0);

        int missing = 0;

        for (int i = base; i < base + count; i++) {
            if (i == lost && !lossDone) {
                ch = '0';
                lossDone = true;
                cout << "Frame " << i << " lost\n";
            } else {
                ch = '0' + i;
                cout << "Sending frame " << i << endl;
            }

            send(s, &ch, 1, 0);
        }

        for (int i = base; i < base + count; i++) {
            recv(s, &ch, 1, 0);

            if (ch == '0') {
                missing = i;
            } else {
                cout << "ACK received: " << ch << endl;
            }
        }

        if (missing != 0) {
            cout << "Retransmitting only frame " << missing << endl;

            ch = '1';
            send(s, &ch, 1, 0);

            ch = '0' + missing;
            send(s, &ch, 1, 0);

            recv(s, &ch, 1, 0);
            cout << "ACK received: " << ch << endl;
        }

        base = base + count;
    }

    ch = '0';
    send(s, &ch, 1, 0);

    closesocket(s);
    WSACleanup();
    return 0;
}
