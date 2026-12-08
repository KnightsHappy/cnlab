
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket;
    serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server, client;
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&server, sizeof(server));

    cout << "Server started. Waiting for packets...\n";

    int expectedSeq = 0;

    // Used to demonstrate a lost ACK
    bool dropFirstAck = true;

    while (true)
    {
        char buffer[1024] = {0};
        int clientSize = sizeof(client);

        int bytes = recvfrom(serverSocket, buffer, sizeof(buffer) - 1,
            0, (sockaddr*)&client, &clientSize);

        if (bytes <= 0)
            continue;

        buffer[bytes] = '\0';

        string packet = buffer;
        int seq = packet[0] - '0';
        string message = packet.substr(2);

        cout << "\nPacket received: " << packet << endl;

        if (seq == expectedSeq)
        {
            cout << "New packet accepted: " << message << endl;

            expectedSeq = 1 - expectedSeq;
        }
        else
        {
            cout << "Duplicate packet detected. Discarding...\n";
        }

        string ack = "ACK#" + to_string(expectedSeq);

        // Simulate loss of the first ACK
        if (dropFirstAck)
        {
            cout << "ACK lost intentionally!\n";
            dropFirstAck = false;
            continue;
        }

        sendto(serverSocket, ack.c_str(), ack.length(), 0,
            (sockaddr*)&client, clientSize);

        cout << "Acknowledgement sent: " << ack << endl;

        if (message == "exit")
            break;
    }

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
