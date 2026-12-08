
#include <iostream>
#include <winsock2.h>
#include <string>
#include <sstream>
#include <map>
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

    cout << "Selective Repeat Receiver Started...\n";

    int expectedSeq = 0;

    // Store out-of-order packets
    map<int, string> received;

    // Drop Packet 2 only once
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
        string type, message;
        int seq;

        stringstream ss(packet);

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

        if (seq >= expectedSeq)
        {
            if (received.find(seq) == received.end())
            {
                received[seq] = message;

                if (seq == expectedSeq)
                {
                    cout << "Packet " << seq
                         << " received correctly: " << message << endl;
                }
                else
                {
                    cout << "Packet " << seq
                         << " received out of order and buffered.\n";
                }
            }
            else
            {
                cout << "Duplicate packet received.\n";
            }

            // Deliver packets in correct order
            while (received.find(expectedSeq) != received.end())
            {
                cout << "Delivering Packet "
                     << expectedSeq << " to application.\n";

                received.erase(expectedSeq);
                expectedSeq++;
            }
        }
        else
        {
            cout << "Duplicate packet. Already delivered.\n";
        }

        // Send individual acknowledgement
        string ack = "ACK#" + to_string(seq);

        sendto(serverSocket, ack.c_str(), ack.length(), 0,
            (sockaddr*)&client, clientSize);

        cout << "Sending " << ack << endl;
    }

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
