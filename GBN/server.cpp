
#include <iostream>
#include <winsock2.h>
#include <string>
#include <sstream>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server, client;

    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&server, sizeof(server));

    cout << "Go-Back-N Receiver Started...\n";

    int expectedSeq = 0;
    bool dropPacket = true;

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
        stringstream ss(packet);

        string type, message;
        int seq;

        getline(ss, type, '#');
        ss >> seq;
        ss.ignore();
        getline(ss, message);

        cout << "\nReceived: " << packet << endl;

        // Simulate loss of Packet 2
        if (seq == 2 && dropPacket)
        {
            cout << "Packet 2 lost intentionally!\n";
            dropPacket = false;
            continue;
        }

        if (seq == expectedSeq)
        {
            cout << "Packet " << seq << " accepted: "
                 << message << endl;

            expectedSeq++;
        }
        else
        {
            cout << "Out of order / duplicate packet discarded!\n";
        }

        // Cumulative ACK: next expected sequence number
        string ack = "ACK#" + to_string(expectedSeq);

        sendto(serverSocket, ack.c_str(), ack.length(), 0,
            (sockaddr*)&client, clientSize);

        cout << "Sending " << ack << endl;
    }

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
