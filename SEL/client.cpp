
#include <iostream>
#include <winsock2.h>
#include <string>
#include <vector>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);

    string ip;

    cout << "Enter Server IP: ";
    cin >> ip;

    server.sin_addr.s_addr = inet_addr(ip.c_str());

    // Timeout = 3 seconds
    int timeout = 3000;

    setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO,
        (char*)&timeout, sizeof(timeout));

    int n, windowSize = 4;

    cout << "Enter number of packets: ";
    cin >> n;

    vector<string> data(n);
    vector<bool> acked(n, false);

    for (int i = 0; i < n; i++)
    {
        cout << "Enter data for packet " << i << ": ";
        cin >> data[i];
    }

    int base = 0;
    int nextSeq = 0;

    while (base < n)
    {
        // Send packets within the window
        while (nextSeq < base + windowSize && nextSeq < n)
        {
            string packet = "DATA#" + to_string(nextSeq)
                            + "#" + data[nextSeq];

            cout << "\nSending Packet " << nextSeq << endl;

            sendto(clientSocket, packet.c_str(), packet.length(), 0,
                (sockaddr*)&server, sizeof(server));

            nextSeq++;
        }

        // Wait for individual ACK
        char buffer[1024] = {0};

        sockaddr_in from;
        int fromSize = sizeof(from);

        int bytes = recvfrom(clientSocket, buffer, sizeof(buffer) - 1,
            0, (sockaddr*)&from, &fromSize);

        if (bytes > 0)
        {
            buffer[bytes] = '\0';

            string ack = buffer;

            cout << "\nReceived: " << ack << endl;

            if (ack.find("ACK#") == 0)
            {
                int ackNum = stoi(ack.substr(4));

                if (ackNum >= base && ackNum < nextSeq && !acked[ackNum])
                {
                    acked[ackNum] = true;

                    cout << "Packet " << ackNum
                         << " acknowledged.\n";
                }
            }

            // Slide window over consecutively ACKed packets
            while (base < n && acked[base])
            {
                base++;
            }

            cout << "Current window base: " << base << endl;
        }
        else
        {
            cout << "\nTimeout! Checking unacknowledged packets...\n";

            // Retransmit ONLY packets without ACK
            for (int i = base; i < nextSeq; i++)
            {
                if (!acked[i])
                {
                    string packet = "DATA#" + to_string(i)
                                    + "#" + data[i];

                    cout << "Retransmitting Packet " << i << endl;

                    sendto(clientSocket, packet.c_str(), packet.length(), 0,
                        (sockaddr*)&server, sizeof(server));
                }
            }
        }
    }

    cout << "\nAll packets transmitted successfully!\n";

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
