
#include <iostream>
#include <winsock2.h>
#include <cmath>
using namespace std;

#define PI 3.14159265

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

    int len = sizeof(client);
    clientSocket = accept(serverSocket, (sockaddr*)&client, &len);

    cout << "Client connected!" << endl;

    int choice;
    double angle, result = 0;

    recv(clientSocket, (char*)&choice, sizeof(choice), 0);
    recv(clientSocket, (char*)&angle, sizeof(angle), 0);

    double rad = angle * PI / 180.0;

    switch(choice)
    {
        case 1:
            result = sin(rad);
            break;

        case 2:
            result = cos(rad);
            break;

        case 3:
            if(fabs(cos(rad)) < 1e-10)
                result = 999999;
            else
                result = tan(rad);
            break;

        case 4:
            if(angle >= -1 && angle <= 1)
                result = asin(angle) * 180.0 / PI;
            else
                result = 999999;
            break;

        case 5:
            if(angle >= -1 && angle <= 1)
                result = acos(angle) * 180.0 / PI;
            else
                result = 999999;
            break;

        case 6:
            result = atan(angle) * 180.0 / PI;
            break;

        default:
            result = 999999;
    }

    send(clientSocket, (char*)&result, sizeof(result), 0);

    cout << "Calculation completed!" << endl;

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
