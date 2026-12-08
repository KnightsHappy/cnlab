
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

// Detect and correct error
string decode(string code)
{
    int b[13] = {0};

    for (int i = 1; i <= 12; i++)
        b[i] = code[i - 1] - '0';

    int p[] = {1, 2, 4, 8};
    int syndrome = 0;

    // Calculate syndrome
    for (int k = 0; k < 4; k++)
    {
        int parity = 0;

        for (int i = 1; i <= 12; i++)
        {
            if (i & p[k])
                parity ^= b[i];
        }

        if (parity != 0)
            syndrome += p[k];
    }

    // Correct error
    if (syndrome != 0)
    {
        cout << "\nError detected at position: "
             << syndrome << endl;

        b[syndrome] = 1 - b[syndrome];

        cout << "Error corrected!" << endl;
    }
    else
    {
        cout << "\nNo error detected!" << endl;
    }

    // Extract original 8 data bits
    int pos[] = {3, 5, 6, 7, 9, 10, 11, 12};

    string data = "";

    for (int i = 0; i < 8; i++)
        data += char(b[pos[i]] + '0');

    return data;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr, client;
    int size = sizeof(client);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));

    cout << "Server waiting for data..." << endl;

    char buffer[100];

    int n = recvfrom(server, buffer, sizeof(buffer) - 1,
                     0, (sockaddr*)&client, &size);

    if (n == 12)
    {
        buffer[n] = '\0';

        string received(buffer);

        cout << "\nReceived Hamming Code: "
             << received << endl;

        string corrected = decode(received);

        cout << "\nCorrected original binary data: "
             << corrected << endl;
    }
    else
    {
        cout << "Invalid packet received!" << endl;
    }

    closesocket(server);
    WSACleanup();

    return 0;
}
