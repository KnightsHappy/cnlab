
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <vector>
#include <string>
using namespace std;

#define PORT 8080

vector<SOCKET> clients;
CRITICAL_SECTION cs;

// Send complete message
bool sendAll(SOCKET sock, const string &message) {
    int total = 0;
    int length = message.length();

    while (total < length) {
        int sent = send(sock, message.c_str() + total,
                        length - total, 0);

        if (sent <= 0)
            return false;

        total += sent;
    }

    return true;
}

// Send message to all connected clients
void broadcastMessage(const string &message) {
    EnterCriticalSection(&cs);

    for (int i = 0; i < clients.size(); i++) {
        sendAll(clients[i], message);
    }

    LeaveCriticalSection(&cs);
}

// Thread function for every client
DWORD WINAPI handleClient(LPVOID arg) {
    SOCKET clientSocket = (SOCKET)arg;

    char buffer[1024];
    string pending;

    while (true) {
        int bytes = recv(clientSocket, buffer,
                         sizeof(buffer), 0);

        if (bytes <= 0)
            break;

        pending.append(buffer, bytes);

        size_t pos;

        while ((pos = pending.find('\n')) != string::npos) {
            string message = pending.substr(0, pos);
            pending.erase(0, pos + 1);

            if (!message.empty()) {
                cout << message << endl;
                broadcastMessage(message + "\n");
            }
        }
    }

    EnterCriticalSection(&cs);

    for (int i = 0; i < clients.size(); i++) {
        if (clients[i] == clientSocket) {
            clients.erase(clients.begin() + i);
            break;
        }
    }

    LeaveCriticalSection(&cs);

    closesocket(clientSocket);

    cout << "Client disconnected." << endl;

    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    InitializeCriticalSection(&cs);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr,
         sizeof(serverAddr));

    listen(serverSocket, 5);

    cout << "Chat Server Started!" << endl;
    cout << "Waiting for clients..." << endl;

    while (true) {
        SOCKET clientSocket = accept(serverSocket, NULL, NULL);

        if (clientSocket == INVALID_SOCKET)
            continue;

        EnterCriticalSection(&cs);
        clients.push_back(clientSocket);
        LeaveCriticalSection(&cs);

        cout << "New client connected!" << endl;

        HANDLE hThread = CreateThread(
            NULL, 0, handleClient,
            (LPVOID)clientSocket, 0, NULL
        );

        if (hThread != NULL)
            CloseHandle(hThread);
        else {
            EnterCriticalSection(&cs);
            clients.erase(clients.end() - 1);
            LeaveCriticalSection(&cs);
            closesocket(clientSocket);
        }
    }

    closesocket(serverSocket);
    DeleteCriticalSection(&cs);
    WSACleanup();

    return 0;
}
