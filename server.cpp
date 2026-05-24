#include <iostream>
#include <winsock2.h>
#include <cstring>
#pragma comment(lib, "ws2_32.lib")
using namespace std;
int main() {
	WSAData wsadata;
	if (WSAStartup(MAKEWORD(2, 2), &wsadata) != 0) {
		cerr << "ERROR: Invalid WSAStartup. " << WSAGetLastError();
		Sleep(5000);
		return 1;
	}
	SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
	sockaddr_in serverAddr;
	serverAddr.sin_family = AF_INET; // ipv4
	serverAddr.sin_port = htons(5555);
	serverAddr.sin_addr.s_addr = INADDR_ANY;
	if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
		cerr << "Error bind: " << WSAGetLastError();
		closesocket(serverSocket);
		WSACleanup();
		Sleep(5000);
		return 1;
	}
	cout << "[SERVER] Connected. Port: 5555" << endl;
	if (listen(serverSocket, SOMAXCONN) == SOCKET_ERROR) {
		cerr << "Error listen " << WSAGetLastError();
		closesocket(serverSocket);
		WSACleanup();
		Sleep(5000);
		return 1;
	}
	SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);
	if (clientSocket == INVALID_SOCKET) {
		cerr << "Error accept " << WSAGetLastError();
		closesocket(serverSocket);
		WSACleanup();
		Sleep(5000);
		return 1;
	}
	char buffer[1024];
	while (true) {
		memset(buffer, 0, sizeof(buffer));
		int bufferReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
		if (bufferReceived > 0) {
			cout << "[CLIENT]: " << buffer << endl;
		}
		else if (bufferReceived == 0) {
			cout << "[SERVER] Client disconnected" << endl;
			Sleep(5000);
			break;
		}
		else {
			cerr << "Error have info. " << WSAGetLastError();
			Sleep(5000);
			break;
		}
	}
	closesocket(serverSocket);
	closesocket(clientSocket);
	WSACleanup();
}