
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

string generator = "10101";

// Performs XOR division and returns the 4-bit remainder
string calculateRemainder(string data)
{
    for (int i = 0; i <= (int)data.length() - (int)generator.length(); i++)
    {
        if (data[i] == '1')
        {
            for (int j = 0; j < generator.length(); j++)
            {
                data[i + j] =
                    (data[i + j] == generator[j]) ? '0' : '1';
            }
        }
    }

    return data.substr(data.length() - 4);
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));

    cout << "Server waiting for data..." << endl;

    char buffer[1024];
    sockaddr_in clientAddr;
    int clientLen = sizeof(clientAddr);

    int bytes = recvfrom(serverSocket, buffer, sizeof(buffer) - 1, 0,
                         (sockaddr*)&clientAddr, &clientLen);

    if (bytes > 0)
    {
        buffer[bytes] = '\0';
        string received = buffer;

        cout << "\nReceived Codeword: " << received << endl;

        bool valid = true;

        for (char bit : received)
        {
            if (bit != '0' && bit != '1')
                valid = false;
        }

        if (!valid || received.length() < 5)
        {
            cout << "Invalid codeword!" << endl;
        }
        else
        {
            string remainder = calculateRemainder(received);

            cout << "CRC Remainder: " << remainder << endl;

            if (remainder == "0000")
                cout << "No Error Detected!" << endl;
            else
                cout << "Error Detected!" << endl;
        }
    }

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
