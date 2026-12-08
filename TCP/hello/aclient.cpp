
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;

    // Initialize Winsock
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0)
    {
        cout << "WSAStartup failed!" << endl;
        return 1;
    }

    SOCKET clientSocket;
    sockaddr_in server = {};

    // Create socket
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    // Configure server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(clientSocket, (sockaddr*)&server,
                sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Connection failed! Error: " << WSAGetLastError() << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    // Send message
    string msg = "Hello Server!";

    if (send(clientSocket, msg.c_str(), msg.size(), 0) == SOCKET_ERROR)
    {
        cout << "Send failed!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Message sent to server." << endl;

    char buffer[1024] = {0};

    // Receive message
    int bytes = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

    if (bytes > 0)
    {
        buffer[bytes] = '\0';
        cout << "Server says: " << buffer << endl;
    }
    else if (bytes == 0)
    {
        cout << "Server disconnected!" << endl;
    }
    else
    {
        cout << "Receive failed!" << endl;
    }

    // Close socket
    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
