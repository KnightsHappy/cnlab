
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>
using namespace std;

#define PORT 8080

SOCKET clientSocket;

// Thread function to receive messages
DWORD WINAPI receiveMessages(LPVOID arg) {
    char buffer[1024];

    while (true) {
        int bytes = recv(clientSocket, buffer,
                         sizeof(buffer), 0);

        if (bytes <= 0) {
            cout << "\nDisconnected from server." << endl;
            break;
        }

        cout << "\n" << string(buffer, bytes) << flush;
    }

    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    string ip, username;

    cout << "Enter server IP address: ";
    cin >> ip;
    cin.ignore();

    cout << "Enter your name: ";
    getline(cin, username);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr(ip.c_str());

    if (connect(clientSocket, (sockaddr*)&serverAddr,
                sizeof(serverAddr)) == SOCKET_ERROR) {
        cout << "Connection failed!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "\nWelcome, " << username << "!" << endl;
    cout << "Connected to Chat Server!" << endl;
    cout << "Type 'exit' to leave the chat." << endl;

    // Create receiving thread
    HANDLE hThread = CreateThread(
        NULL, 0, receiveMessages,
        NULL, 0, NULL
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

        if (message == "exit")
            break;

        // Attach sender's name to message
        message = username + ": " + message + "\n";

        int total = 0;

        while (total < (int)message.size()) {
            int sent = send(clientSocket,
                            message.c_str() + total,
                            (int)message.size() - total, 0);

            if (sent <= 0)
                break;

            total += sent;
        }

        if (total < (int)message.size())
            break;
    }

    shutdown(clientSocket, SD_BOTH);

    WaitForSingleObject(hThread, INFINITE);

    CloseHandle(hThread);
    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
