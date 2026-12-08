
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

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr{}, clientAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));

    cout << "UDP Server waiting for file..." << endl;

    int clientLen = sizeof(clientAddr);
    Packet packet;
    int expectedSeq = 0;
    ofstream file;
    string filename;

    while (true) {
        int received = recvfrom(serverSocket, (char*)&packet,
            sizeof(packet), 0,
            (sockaddr*)&clientAddr, &clientLen);

        if (received <= 0)
            continue;

        int ack = -1;

        if (packet.seq == expectedSeq) {
            if (expectedSeq == 0) {
                // First packet contains the filename
                filename = string(packet.data, packet.size);

                size_t pos = filename.find_last_of("/\\");
                if (pos != string::npos)
                    filename = filename.substr(pos + 1);

                filename = "received_" + filename;
                file.open(filename, ios::binary);

                cout << "Receiving: " << filename << endl;
            }
            else if (packet.size == 0) {
                // End of file
                ack = packet.seq;
                int sent = sendto(serverSocket, (char*)&ack,
                    sizeof(ack), 0,
                    (sockaddr*)&clientAddr, clientLen);

                cout << "File received successfully!" << endl;
                break;
            }
            else {
                file.write(packet.data, packet.size);
            }

            ack = packet.seq;
            expectedSeq++;
        }
        else if (packet.seq < expectedSeq) {
            // Duplicate packet: acknowledge it again
            ack = packet.seq;
        }
        else {
            // Out-of-order packet: ask sender to retry
            ack = expectedSeq - 1;
        }

        sendto(serverSocket, (char*)&ack, sizeof(ack), 0,
            (sockaddr*)&clientAddr, clientLen);
    }

    if (file.is_open())
        file.close();

    closesocket(serverSocket);
    WSACleanup();
    return 0;
}
