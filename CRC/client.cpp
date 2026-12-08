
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
    string data;

    cout << "Enter binary data: ";
    cin >> data;

    if (data.empty())
    {
        cout << "Invalid input!" << endl;
        return 0;
    }

    for (char bit : data)
    {
        if (bit != '0' && bit != '1')
        {
            cout << "Enter only 0s and 1s!" << endl;
            return 0;
        }
    }

    // Append four zeros and calculate CRC
    string remainder = calculateRemainder(data + "0000");

    // Append CRC to original data
    string codeword = data + remainder;

    cout << "\nGenerator: " << generator << endl;
    cout << "CRC Remainder: " << remainder << endl;
    cout << "Generated Codeword: " << codeword << endl;

    // Optional error injection
    int choice;
    cout << "\nDo you want to introduce an error? (1=Yes, 0=No): ";
    cin >> choice;

    if (choice == 1)
    {
        int position;
        cout << "Enter bit position to change (1-" << codeword.length() << "): ";
        cin >> position;

        if (position >= 1 && position <= codeword.length())
        {
            codeword[position - 1] =
                (codeword[position - 1] == '0') ? '1' : '0';

            cout << "Modified Codeword: " << codeword << endl;
        }
        else
        {
            cout << "Invalid position!" << endl;
            return 0;
        }
    }

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    sendto(clientSocket, codeword.c_str(), codeword.length(), 0,
           (sockaddr*)&serverAddr, sizeof(serverAddr));

    cout << "\nCodeword sent to server!" << endl;

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
