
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

    SOCKET serverSocket, clientSocket;
    sockaddr_in server = {}, client = {};

    // Create socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    // Configure server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(serverSocket, (sockaddr*)&server,
             sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Bind failed! Error: " << WSAGetLastError() << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    // Listen for clients
    if (listen(serverSocket, 1) == SOCKET_ERROR)
    {
        cout << "Listen failed!" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Waiting for client..." << endl;

    // Accept client
    int len = sizeof(client);
    clientSocket = accept(serverSocket, (sockaddr*)&client, &len);

    if (clientSocket == INVALID_SOCKET)
    {
        cout << "Accept failed!" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    char buffer[1024] = {0};

    // Receive message
    int bytes = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

    if (bytes > 0)
    {
        buffer[bytes] = '\0';
        cout << "Client says: " << buffer << endl;
    }
    else if (bytes == 0)
    {
        cout << "Client disconnected!" << endl;
    }
    else
    {
        cout << "Receive failed!" << endl;
    }

    // Send message
    string msg = "Hello Client!";

    if (bytes > 0)
    {
        if (send(clientSocket, msg.c_str(), msg.size(), 0) == SOCKET_ERROR)
        {
            cout << "Send failed!" << endl;
        }
        else
        {
            cout << "Message sent to client." << endl;
        }
    }

    // Close sockets
    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
