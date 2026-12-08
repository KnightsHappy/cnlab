
#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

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
        cout << "Bind failed! Error: "
             << WSAGetLastError() << endl;

        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    // Listen for client
    if (listen(serverSocket, 1) == SOCKET_ERROR)
    {
        cout << "Listen failed!" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Waiting for client..." << endl;

    int len = sizeof(client);

    // Accept client
    clientSocket = accept(serverSocket, (sockaddr*)&client, &len);

    if (clientSocket == INVALID_SOCKET)
    {
        cout << "Accept failed!" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Client connected!" << endl;

    // Open output file
    ofstream file("received.txt", ios::binary);

    if (!file)
    {
        cout << "File creation failed!" << endl;
        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    char buffer[1024];
    int bytes;
    bool failed = false;

    // Receive file
    while ((bytes = recv(clientSocket, buffer,
                         sizeof(buffer), 0)) > 0)
    {
        file.write(buffer, bytes);

        if (!file)
        {
            cout << "File writing failed!" << endl;
            failed = true;
            break;
        }
    }

    if (bytes == SOCKET_ERROR)
    {
        cout << "Receive failed! Error: "
             << WSAGetLastError() << endl;
        failed = true;
    }

    file.close();

    if (!file)
    {
        cout << "File closing/writing failed!" << endl;
        failed = true;
    }

    if (!failed)
        cout << "File received successfully!" << endl;

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return failed ? 1 : 0;
}
