
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <vector>
#include <string>

using namespace std;

#define PORT 8080

// Global declarations
SOCKET serverSocket;

struct Client {
    sockaddr_in address;
};

vector<Client> clients;
CRITICAL_SECTION cs;

// Check whether client is already registered
bool isClientPresent(sockaddr_in addr) {
    for (int i = 0; i < clients.size(); i++) {
        if (clients[i].address.sin_addr.s_addr == addr.sin_addr.s_addr &&
            clients[i].address.sin_port == addr.sin_port) {
            return true;
        }
    }
    return false;
}

// Broadcast message to all registered clients
void broadcastMessage(string message, sockaddr_in sender) {
    EnterCriticalSection(&cs);

    for (int i = 0; i < clients.size(); i++) {
        sendto(serverSocket, message.c_str(),
               (int)message.size(), 0,
               (sockaddr*)&clients[i].address,
               sizeof(clients[i].address));
    }

    LeaveCriticalSection(&cs);
}

// Thread to receive messages
DWORD WINAPI receiveMessages(LPVOID arg) {
    char buffer[1024];

    while (true) {
        sockaddr_in clientAddr{};
        int clientLen = sizeof(clientAddr);

        int bytes = recvfrom(
            serverSocket,
            buffer,
            sizeof(buffer),
            0,
            (sockaddr*)&clientAddr,
            &clientLen
        );

        if (bytes == SOCKET_ERROR) {
            break;
        }

        if (bytes <= 0)
            continue;

        string message(buffer, bytes);

        EnterCriticalSection(&cs);

        if (!isClientPresent(clientAddr)) {
            Client c;
            c.address = clientAddr;
            clients.push_back(c);

            cout << "New client joined!" << endl;
        }

        LeaveCriticalSection(&cs);

        // Check whether client wants to exit
        if (message.size() >= 5 &&
            message.substr(message.size() - 5) == "|EXIT") {

            EnterCriticalSection(&cs);

            for (int i = 0; i < clients.size(); i++) {
                if (clients[i].address.sin_addr.s_addr ==
                    clientAddr.sin_addr.s_addr &&
                    clients[i].address.sin_port ==
                    clientAddr.sin_port) {

                    clients.erase(clients.begin() + i);
                    break;
                }
            }

            LeaveCriticalSection(&cs);

            cout << message << " disconnected." << endl;
            continue;
        }

        cout << message << endl;

        broadcastMessage(message, clientAddr);
    }

    return 0;
}

int main() {
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "WSAStartup failed!" << endl;
        return 1;
    }

    InitializeCriticalSection(&cs);

    // Create UDP socket
    serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (serverSocket == INVALID_SOCKET) {
        cout << "Socket creation failed!" << endl;
        DeleteCriticalSection(&cs);
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddr{};

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(serverSocket, (sockaddr*)&serverAddr,
             sizeof(serverAddr)) == SOCKET_ERROR) {

        cout << "Bind failed!" << endl;

        closesocket(serverSocket);
        DeleteCriticalSection(&cs);
        WSACleanup();
        return 1;
    }

    cout << "UDP Chat Server Started!" << endl;
    cout << "Port: " << PORT << endl;
    cout << "Waiting for clients..." << endl;

    // Create receiver thread
    HANDLE hThread = CreateThread(
        NULL, 0, receiveMessages, NULL, 0, NULL
    );

    if (hThread == NULL) {
        cout << "Thread creation failed!" << endl;

        closesocket(serverSocket);
        DeleteCriticalSection(&cs);
        WSACleanup();
        return 1;
    }

    cout << "Press Enter to stop server." << endl;

    cin.get();

    // Close socket to stop receiver thread
    closesocket(serverSocket);

    WaitForSingleObject(hThread, INFINITE);

    CloseHandle(hThread);

    DeleteCriticalSection(&cs);

    WSACleanup();

    cout << "Server stopped." << endl;

    return 0;
}
