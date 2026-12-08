
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket;
    clientSocket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);

    cout << "Enter server IP address: ";
    string ip;
    cin >> ip;

    server.sin_addr.s_addr = inet_addr(ip.c_str());

    // Set timeout of 3 seconds
    int timeout = 3000;
    setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO,
        (char*)&timeout, sizeof(timeout));

    int seq = 0;

    while (true)
    {
        string message;

        cout << "\nEnter message (exit to stop): ";
        cin >> message;

        string packet = to_string(seq) + "#" + message;

        bool acknowledged = false;

        while (!acknowledged)
        {
            cout << "\nSending packet: " << packet << endl;

            sendto(clientSocket, packet.c_str(), packet.length(), 0,
                (sockaddr*)&server, sizeof(server));

            char buffer[1024] = {0};

            sockaddr_in from;
            int fromSize = sizeof(from);

            int bytes = recvfrom(clientSocket, buffer, sizeof(buffer) - 1,
                0, (sockaddr*)&from, &fromSize);

            if (bytes > 0)
            {
                buffer[bytes] = '\0';

                string ack = buffer;
                cout << "Received: " << ack << endl;

                int nextSeq = 1 - seq;

                if (ack == "ACK#" + to_string(nextSeq))
                {
                    cout << "Packet successfully acknowledged!\n";
                    acknowledged = true;
                    seq = nextSeq;
                }
            }
            else
            {
                cout << "ACK not received. Timeout!\n";
                cout << "Retransmitting packet...\n";
            }
        }

        if (message == "exit")
            break;
    }

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
