#include <iostream>
#include <string>
#include <WS2tcpip.h>
#include <thread>
#include <stdlib.h>
#pragma comment (lib, "ws2_32.lib")
using namespace std;

#define BUF_SIZE 1024
#define CYAN_COLOR 1
#define DEFAULT_COLOR 0

void boja(int x)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    if (x == 0)
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    else if (x == 1)
        SetConsoleTextAttribute(hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN);
    else if (x == 2)
        SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
}

void print_msg(const char msg[], int len)
{
    boja(CYAN_COLOR);
    for (int i = 0;i < len;i++) { Sleep(55); cout << msg[i]; }
    boja(DEFAULT_COLOR);
}

void receiveMessages(SOCKET sock) 
{
    char buf[BUF_SIZE];
    sockaddr_in recvAddr;
    int recvAddrSize = sizeof(recvAddr);

    while (true) 
    {
        int bytesReceived = recvfrom(sock, buf, BUF_SIZE, 0, (sockaddr*)&recvAddr, &recvAddrSize);
        if (bytesReceived == SOCKET_ERROR) 
        {
            cerr << "Error in recvfrom. Quitting" << endl;
            break;
        }
        else 
        {
            cout << endl << "Primljeno: ";
            print_msg(buf, bytesReceived);
            cout << endl << endl;
            cout << "Unesi poruku: ";
        }
    }
}

int main(int argc, char* argv[])
{
    if (argc != 2)
        return -1;

    system("cls");
    cout << endl << "-------------------------------------" << endl;
    WSADATA wsData;
    int wsResult = WSAStartup(0x0202, &wsData);
    if (wsResult != 0) {
        cerr << "Greska pri inicijalizaciji WinSock-a!" << endl;
        return -1;
    }
    else
        cout << "  Biblioteka inicijalizovana..." << endl;

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock == INVALID_SOCKET) {
        cerr << "Greska pri inicijalizaciji Socket-a!" << endl;
        WSACleanup();
        return -1;
    }
    else
        cout << "  Socket inicijalizovan..." << endl;

    sockaddr_in recvAddr;
    recvAddr.sin_family = AF_INET;
    recvAddr.sin_port = htons(2222); // Port za prijem poruka
    recvAddr.sin_addr.S_un.S_addr = INADDR_ANY; // Prihvataj poruke sa bilo koje adrese
    bind(sock, (sockaddr*)&recvAddr, sizeof(recvAddr));

    // Pokretanje niti za prijem poruka
    thread recvThread(receiveMessages, sock);

    string msg;
    sockaddr_in sendAddr;
    sendAddr.sin_family = AF_INET;
    sendAddr.sin_port = htons(1111); // Port za slanje poruka
    inet_pton(AF_INET, argv[1], &sendAddr.sin_addr); // Adresa za slanje poruka

    cout << "  UDP konekcija uspesno uspostavljena." << endl;
    cout << "-------------------------------------" << endl;
    while (true) 
    {
        cout << "Unesite poruku: ";
        getline(cin, msg);
        sendto(sock, msg.c_str(), msg.size() + 1, 0, (sockaddr*)&sendAddr, sizeof(sendAddr));
    }
    recvThread.join();

    closesocket(sock);
    WSACleanup();

    return 0;
}
