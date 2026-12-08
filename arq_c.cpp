
#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(5002);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    int n, lost;
    cout << "Enter number of frames: ";
    cin >> n;

    cout << "Enter frame whose ACK is lost (0 for none): ";
    cin >> lost;

    char ch = '0' + n;
    send(s, &ch, 1, 0);

    int seq = 0;

    for (int i = 1; i <= n; i++) {
        char sequence = '0' + seq;
        char data = 'A' + i - 1;
        char ack;

        cout << "Sending frame: " << data << endl;

        send(s, &sequence, 1, 0);
        send(s, &data, 1, 0);

        recv(s, &ack, 1, 0);

        if (i == lost) {
            cout << "ACK lost. Retransmitting frame...\n";

            send(s, &sequence, 1, 0);
            send(s, &data, 1, 0);

            recv(s, &ack, 1, 0);
        }

        cout << "ACK received: " << ack << endl;

        seq = 1 - seq;
    }

    closesocket(s);
    WSACleanup();
    return 0;
}
