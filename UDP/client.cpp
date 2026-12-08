
#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <cstring>
#include <cstddef>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080
#define SIZE 1024

struct Packet {
    int seq;
    int size;
    char data[SIZE];
};

bool sendPacket(SOCKET sock, sockaddr_in serverAddr,
                Packet &packet) {
    int packetLength = (int)offsetof(Packet, data) + packet.size;

    for (int attempt = 1; attempt <= 10; attempt++) {
        sendto(sock, (char*)&packet, packetLength, 0,
            (sockaddr*)&serverAddr, sizeof(serverAddr));

        int ack;
        sockaddr_in fromAddr{};
        int fromLen = sizeof(fromAddr);

        int received = recvfrom(sock, (char*)&ack, sizeof(ack), 0,
            (sockaddr*)&fromAddr, &fromLen);

        if (received == sizeof(ack) && ack == packet.seq)
            return true;

        cout << "No correct ACK. Retrying packet "
             << packet.seq << "..." << endl;
    }

    return false;
}

bool transferFile(SOCKET sock, sockaddr_in serverAddr,
                  string filename) {
    ifstream file(filename, ios::binary);

    if (!file) {
        cout << "File not found!" << endl;
        return false;
    }

    Packet packet{};

    // Send filename first
    packet.seq = 0;
    packet.size = (int)filename.size();
    memcpy(packet.data, filename.c_str(), packet.size);

    if (!sendPacket(sock, serverAddr, packet)) {
        cout << "Could not send filename." << endl;
        file.close();
        return false;
    }

    int seq = 1;

    // Send file data
    while (file) {
        file.read(packet.data, SIZE);
        int bytesRead = (int)file.gcount();

        if (bytesRead == 0)
            break;

        packet.seq = seq;
        packet.size = bytesRead;

        if (!sendPacket(sock, serverAddr, packet)) {
            cout << "Transfer failed at packet " << seq << endl;
            file.close();
            return false;
        }

        cout << "Sent packet: " << seq << endl;
        seq++;
    }

    // Send end-of-file packet
    packet.seq = seq;
    packet.size = 0;

    bool success = sendPacket(sock, serverAddr, packet);

    file.close();

    if (success)
        cout << "File transferred successfully!" << endl;
    else
        cout << "Transfer incomplete!" << endl;

    return success;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket = socket(AF_INET, SOCK_DGRAM, 0);

    DWORD timeout = 1000;
    setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO,
        (char*)&timeout, sizeof(timeout));

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);

    string ip;
    cout << "Enter server IP address: ";
    cin >> ip;

    serverAddr.sin_addr.s_addr = inet_addr(ip.c_str());

    int choice;
    string filename;

    do {
        cout << "\n===== UDP FILE TRANSFER MENU =====" << endl;
        cout << "1. Transfer Script File" << endl;
        cout << "2. Transfer Text File" << endl;
        cout << "3. Transfer Audio File" << endl;
        cout << "4. Transfer Video File" << endl;
        cout << "5. Exit" << endl;

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter script filename: ";
                cin >> filename;
                transferFile(clientSocket, serverAddr, filename);
                break;

            case 2:
                cout << "Enter text filename: ";
                cin >> filename;
                transferFile(clientSocket, serverAddr, filename);
                break;

            case 3:
                cout << "Enter audio filename: ";
                cin >> filename;
                transferFile(clientSocket, serverAddr, filename);
                break;

            case 4:
                cout << "Enter video filename: ";
                cin >> filename;
                transferFile(clientSocket, serverAddr, filename);
                break;

            case 5:
                cout << "\nExiting UDP File Transfer..." << endl;
                break;

            default:
                cout << "Invalid choice! Try again." << endl;
        }

    } while (choice != 5);

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
