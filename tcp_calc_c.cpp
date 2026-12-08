#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s;

    s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(8081);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    double a, b, result;
    char op;

    cout << "Enter first number: ";
    cin >> a;

    cout << "Enter second number: ";
    cin >> b;

    cout << "Enter operator (+, -, *, /, s, c, t): ";
    cin >> op;

    send(s, (char*)&a, sizeof(a), 0);
    send(s, (char*)&b, sizeof(b), 0);
    send(s, &op, sizeof(op), 0);

    recv(s, (char*)&result, sizeof(result), 0);

    cout << "Result: " << result << endl;

    closesocket(s);

    WSACleanup();

    return 0;
}