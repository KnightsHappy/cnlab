
#include <iostream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET serverSocket, clientSocket;
    sockaddr_in server, client;

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&server, sizeof(server));
    listen(serverSocket, 1);

    cout << "Waiting for client..." << endl;

    int len = sizeof(client); //tells the accept() function the maximum memory size of the client address structure
    // so it doesn't cause a buffer overflow while storing the connecting client's IP address and port."
    clientSocket = accept(serverSocket, (sockaddr*)&client, &len);

    cout << "Client connected!" << endl;

    double a, b, result = 0;
    char op;

    recv(clientSocket, (char*)&a, sizeof(a), 0);
    recv(clientSocket, (char*)&op, sizeof(op), 0);
    recv(clientSocket, (char*)&b, sizeof(b), 0);

    switch(op)
    {
        case '+': result = a + b; break;
        case '-': result = a - b; break;
        case '*': result = a * b; break;

        case '/':
            if(b != 0)
                result = a / b;
            else
            {
                result = 0;
                cout << "Division by zero!" << endl;
            }
            break;

        default:
            cout << "Invalid operator!" << endl;
    }

    send(clientSocket, (char*)&result, sizeof(result), 0);

    cout << "Calculation completed!" << endl;

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
