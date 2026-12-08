
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

// Generate Hamming Code
string encode(string data)
{
    int b[13] = {0};

    int pos[] = {3, 5, 6, 7, 9, 10, 11, 12};

    // Place 8 data bits
    for (int i = 0; i < 8; i++)
        b[pos[i]] = data[i] - '0';

    // Calculate parity bits
    int p[] = {1, 2, 4, 8};

    for (int k = 0; k < 4; k++)
    {
        int parity = 0;

        for (int i = 1; i <= 12; i++)
        {
            if ((i & p[k]) && i != p[k])
                parity ^= b[i];
        }

        b[p[k]] = parity;
    }

    string code = "";

    for (int i = 1; i <= 12; i++)
        code += char(b[i] + '0');

    return code;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET client = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    string data;

    cout << "Enter 8-bit binary data: ";
    cin >> data;

    if (data.length() != 8 ||
        data.find_first_not_of("01") != string::npos)
    {
        cout << "Invalid input! Enter exactly 8 binary bits.";
        closesocket(client);
        WSACleanup();
        return 1;
    }

    string encoded = encode(data);

    cout << "\nEncoded Hamming Code: " << encoded << endl;

    int error;

    cout << "\nEnter error position (0 for no error, 1-12): ";
    cin >> error;

    if (error >= 1 && error <= 12)
    {
        encoded[error - 1] =
            (encoded[error - 1] == '0') ? '1' : '0';

        cout << "Error introduced!" << endl;
    }

    sendto(client, encoded.c_str(), encoded.length(), 0,
           (sockaddr*)&server, sizeof(server));

    cout << "\nEncoded data sent to server!" << endl;

    closesocket(client);
    WSACleanup();

    return 0;
}
