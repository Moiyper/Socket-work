#define _WINSOCK_DEPRECATED_NO_WARNINGS   
#include <iostream>
#include <string>
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib") // Линковка библиотеки
using namespace std;
const string SERVER_IP = "127.0.0.1";
const int SERVER_port = 5555;
int main() {
	WSADATA wsadata;
	if (WSAStartup(MAKEWORD(2, 2), &wsadata) != 0) {
		cerr << "WSAStartup error: " << WSAGetLastError() << endl;
		Sleep(5000);
		return 1;
	}
	cout << "[SERVER]:WSADATA: completed" << endl;
	SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (clientSocket == INVALID_SOCKET) {
		cerr << "socket error: " << WSAGetLastError() << endl;
		Sleep(5000);
		return 1;
	}
	cout << "[SERVER]:Create socket: completed" << endl;
	sockaddr_in serverAddr;
	ZeroMemory(&serverAddr, sizeof(serverAddr));
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_port = htons(SERVER_port);
	serverAddr.sin_addr.s_addr = inet_addr(SERVER_IP.c_str());
	cout << "Connecting to server..." << endl;
	while (true) {
		if (connect(clientSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == 0) {
			break;
		}
	}
	cout << "[SERVER]:Connected complete" << endl;
	string message;
	while (true) {
		getline(cin, message);
		int bytesSend = send(clientSocket, message.c_str(), static_cast<int>(message.length()), 0);
		if (bytesSend == SOCKET_ERROR) {
			cerr << "send error: " << WSAGetLastError();
			Sleep(5000);
		}
		if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
			break;
		}
	}
	closesocket(clientSocket);
	WSACleanup();
	cout << "[SERVER]: CONNECT CLOSED. " << endl;
	Sleep(5000);
}
