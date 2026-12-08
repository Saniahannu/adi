
#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET s;
    s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(5003);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    int n, window, lost;

    cout << "Enter total frames: ";
    cin >> n;

    cout << "Enter window size: ";
    cin >> window;

    cout << "Enter lost frame (0 for none): ";
    cin >> lost;

    int base = 1;
    int lossDone = 0;

    while (base <= n) {

        int count = 0;

        for (int i = base; i < base + window && i <= n; i++)
            count++;

        char c = '0' + count;
        send(s, &c, 1, 0);

        for (int i = base; i < base + count; i++) {

            char frame = '0' + i;

            if (i == lost && lossDone == 0) {
                frame = '0';
                lossDone = 1;
                cout << "Frame " << i << " lost." << endl;
            }
            else {
                cout << "Sending Frame " << i << endl;
            }

            send(s, &frame, 1, 0);
        }

        char ack;

        if (recv(s, &ack, 1, 0) <= 0)
            break;

        cout << "ACK received: " << ack << endl;

        base = (ack - '0') + 1;
    }

    char end = '0';
    send(s, &end, 1, 0);

    cout << "All frames sent successfully!" << endl;

    closesocket(s);
    WSACleanup();

    return 0;
}
