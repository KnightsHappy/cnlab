
#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <cstring>
using namespace std;

bool sendAll(SOCKET s, const char* data, int size)
{
    int total = 0;

    while (total < size)
    {
        int n = send(s, data + total, size - total, 0);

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

    string filename;

    cout << "Enter audio/video filename to send: ";
    cin >> filename;

    if (filename.size() >= 256)
    {
        cout << "Filename is too long!" << endl;
        WSACleanup();
        return 1;
    }

    ifstream file(filename, ios::binary);

    if (!file)
    {
        cout << "File not found!" << endl;
        WSACleanup();
        return 1;
    }

    SOCKET clientSocket;
    sockaddr_in server;

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(clientSocket, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Connection failed!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    // Send filename in fixed 256-byte header
    char name[256] = {0};
    strcpy(name, filename.c_str());

    if (!sendAll(clientSocket, name, 256))
    {
        cout << "Filename transmission failed!" << endl;
        file.close();
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    char buffer[1024];
    bool success = true;

    // Send file data
    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0)
    {
        if (!sendAll(clientSocket, buffer, (int)file.gcount()))
        {
            success = false;
            break;
        }
    }

    if (success)
        cout << "File sent successfully!" << endl;
    else
        cout << "File transfer failed!" << endl;

    file.close();

    shutdown(clientSocket, SD_SEND);

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
