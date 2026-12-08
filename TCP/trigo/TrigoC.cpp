
#include <iostream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET clientSocket;
    sockaddr_in server;

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(clientSocket, (sockaddr*)&server, sizeof(server));

    int choice;
    double angle, result;

    cout << "\n--- TRIGONOMETRY CALCULATOR ---" << endl;
    cout << "1. Sin" << endl;
    cout << "2. Cos" << endl;
    cout << "3. Tan" << endl;
    cout << "4. Sin Inverse" << endl;
    cout << "5. Cos Inverse" << endl;
    cout << "6. Tan Inverse" << endl;

    cout << "\nEnter your choice: ";
    cin >> choice;

    cout << "Enter angle/value: ";
    cin >> angle;

    send(clientSocket, (char*)&choice, sizeof(choice), 0);
    send(clientSocket, (char*)&angle, sizeof(angle), 0);

    recv(clientSocket, (char*)&result, sizeof(result), 0);

    if(result == 999999)
        cout << "Invalid input or undefined result!" << endl;
    else
        cout << "Result = " << result << endl;

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
