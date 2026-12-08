
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>

using namespace std;

#define PORT 8080

SOCKET clientSocket;
sockaddr_in serverAddr;
string username;

// Thread to receive messages
DWORD WINAPI receiveMessages(LPVOID arg) {
    char buffer[1024];

    while (true) {
        sockaddr_in fromAddr{};
        int fromLen = sizeof(fromAddr);

        int bytes = recvfrom(
            clientSocket, 
            buffer, 
            sizeof(buffer), 
            0,
            (sockaddr*)&fromAddr,
            &fromLen
        );

        if (bytes == SOCKET_ERROR) {
            break;
        }

        if (bytes > 0) {
            cout << "\n" << string(buffer, bytes) << endl;
            cout << username << ": " << flush;
        }
    }

    return 0;
}

int main() {
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "WSAStartup failed!" << endl;
        return 1;
    }

    // Create UDP socket
    clientSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (clientSocket == INVALID_SOCKET) {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    // Bind--local port
    sockaddr_in localAddr{};
    localAddr.sin_family = AF_INET;
    localAddr.sin_port = htons(0);
    localAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(clientSocket, (sockaddr*)&localAddr,
             sizeof(localAddr)) == SOCKET_ERROR) {
        cout << "Client bind failed! Error: "
             << WSAGetLastError() << endl;

        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    string ip;

    cout << "Enter server IP address: ";
    cin >> ip;
    cin.ignore();

    cout << "Enter your name: ";
    getline(cin, username);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr(ip.c_str());

    cout << "\nConnected to UDP Chat Server!" << endl;
    cout << "Type 'exit' to leave the chat." << endl;

    // Create receiver thread AFTER binding
    HANDLE hThread = CreateThread(
        NULL, 0, receiveMessages, NULL, 0, NULL
    );

    if (hThread == NULL) {
        cout << "Thread creation failed!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    string message;

    while (true) {
        cout << username << ": ";
        getline(cin, message);

        if (message == "exit") {
            string exitMessage = username + "|EXIT";

            sendto(
                clientSocket,
                exitMessage.c_str(),
                (int)exitMessage.size(),
                0,
                (sockaddr*)&serverAddr,
                sizeof(serverAddr)
            );

            break;
        }

        message = username + ": " + message;

        sendto(
            clientSocket,
            message.c_str(),
            (int)message.size(),
            0,
            (sockaddr*)&serverAddr,
            sizeof(serverAddr)
        );
    }

    // Close socket and stop receiver thread
    closesocket(clientSocket);

    WaitForSingleObject(hThread, INFINITE);
    CloseHandle(hThread);

    WSACleanup();

    cout << "Disconnected from chat." << endl;

    return 0;
}
