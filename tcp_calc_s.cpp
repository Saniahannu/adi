#include <iostream>
#include <winsock2.h>
#include <cmath>
using namespace std;

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET serversocket, clientsocket;

    serversocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(8081);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serversocket, (sockaddr*)&server, sizeof(server));

    listen(serversocket, 1);

    cout << "Waiting for client...\n";

    clientsocket = accept(serversocket, NULL, NULL);

    double a, b, result;
    char op;

    recv(clientsocket, (char*)&a, sizeof(a), 0);
    recv(clientsocket, (char*)&b, sizeof(b), 0);
    recv(clientsocket, &op, sizeof(op), 0);

    if (op == '+')
        result = a + b;

    else if (op == '-')
        result = a - b;

    else if (op == '*')
        result = a * b;

    else if (op == '/')
        result = a / b;

    else if (op == 's')
        result = sin(a);

    else if (op == 'c')
        result = cos(a);

    else if (op == 't')
        result = tan(a);

    send(clientsocket, (char*)&result, sizeof(result), 0);

    closesocket(clientsocket);
    closesocket(serversocket);

    WSACleanup();

    return 0;
}