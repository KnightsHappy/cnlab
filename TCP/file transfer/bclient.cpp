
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

    string filename;

    cout << "Enter filename to send: ";
    cin >> filename;

    // Open file
    ifstream file(filename, ios::binary);

    if (!file)
    {
        cout << "File not found!" << endl;
        WSACleanup();
        return 1;
    }

    SOCKET clientSocket;
    sockaddr_in server = {};

    // Create socket
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        file.close();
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
        cout << "Connection failed! Error: "
             << WSAGetLastError() << endl;

        closesocket(clientSocket);
        file.close();
        WSACleanup();
        return 1;
    }

    char buffer[1024];
    bool failed = false;

    // Read and send file
    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0)
    {
        int total = 0;
        int count = file.gcount();
  
        // Handle partial sends
        while (total < count)
        {
            int sent = send(clientSocket, buffer + total,
                            count - total, 0);

            if (sent == SOCKET_ERROR || sent == 0)
            {
                cout << "File sending failed!" << endl;
                failed = true;
                break;
            }

            total += sent;
        }

        if (failed)
            break;
    }

    if (file.bad())
    {
        cout << "File reading failed!" << endl;
        failed = true;
    }

    if (!failed)
        cout << "File sent successfully!" << endl;

    file.close();

    // Inform server that sending is complete
    shutdown(clientSocket, SD_SEND);

    closesocket(clientSocket);
    WSACleanup();

    return failed ? 1 : 0;
}
