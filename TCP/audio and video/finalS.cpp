
#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

bool receiveAll(SOCKET s, char* data, int size)
{
    int total = 0;

    while (total < size)
    {
        int n = recv(s, data + total, size - total, 0);

        if (n <= 0)
            return false;

        total += n;
    }

    return true;
}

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

    char filename[256] = {0};

    // Receive filename
    if (!receiveAll(clientSocket, filename, 256))
    {
        cout << "Filename reception failed!" << endl;
        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    string name = filename;

    // Remove directory path for safety
    size_t pos = name.find_last_of("/\\");
    if (pos != string::npos)
        name = name.substr(pos + 1);

    if (name.empty())
    {
        cout << "Invalid filename!" << endl;
        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Receiving file: " << name << endl;

    ofstream file("received_" + name, ios::binary);

    if (!file)
    {
        cout << "Cannot create output file!" << endl;
        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    char buffer[1024];
    int bytes;

    // Receive file data
    while ((bytes = recv(clientSocket, buffer, sizeof(buffer), 0)) > 0)
    {
        file.write(buffer, bytes);
    }

    file.close();

    cout << "File received successfully!" << endl;
    cout << "Saved as: received_" << name << endl;

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
