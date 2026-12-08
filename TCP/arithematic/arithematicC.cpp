
#include <iostream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET clientSocket;
    sockaddr_in server;

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(clientSocket, (sockaddr*)&server, sizeof(server));

    double a, b, result;
    char op;

    cout << "Enter first number: ";
    cin >> a;

    cout << "Enter operator (+, -, *, /): ";
    cin >> op;

    cout << "Enter second number: ";
    cin >> b;

    send(clientSocket, (char*)&a, sizeof(a), 0);
    send(clientSocket, (char*)&op, sizeof(op), 0);
    send(clientSocket, (char*)&b, sizeof(b), 0);

    recv(clientSocket, (char*)&result, sizeof(result), 0);

    if(op == '/' && b == 0)
        cout << "Error: Division by zero!" << endl;
    else
        cout << "Result = " << result << endl;

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
