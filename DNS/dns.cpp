
#include <iostream>
#include <winsock2.h>

using namespace std;

// Domain to IP
void forwardLookup(string hostname)
{
    hostent *host = gethostbyname(hostname.c_str());

    if (host == NULL) {
        cout << "DNS lookup failed!\n";
        return;
    }

    cout << "IP Address: "
         << inet_ntoa(*(in_addr*)host->h_addr);
}

// IP to Domain
void reverseLookup(string ipAddress)
{
    in_addr ip;
    ip.s_addr = inet_addr(ipAddress.c_str());

    if (ip.s_addr == INADDR_NONE) {
        cout << "Invalid IP address!\n";
        return;
    }

    hostent *host = gethostbyaddr(
        (char*)&ip, sizeof(ip), AF_INET
    );

    if (host == NULL) {
        cout << "Reverse DNS lookup failed!\n";
        return;
    }

    cout << "Domain Name: " << host->h_name;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    int choice;
    string input;

    while (true)
    {
        cout << "\n\n===== DNS LOOKUP =====\n";
        cout << "1. Domain to IP\n";
        cout << "2. IP to Domain\n";
        cout << "3. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 3)
            break;

        cout << "Enter URL or IP: ";
        cin >> input;

        if (choice == 1)
            forwardLookup(input);
        else if (choice == 2)
            reverseLookup(input);
        else
            cout << "Invalid choice!";
    }

    WSACleanup();
    return 0;
}
