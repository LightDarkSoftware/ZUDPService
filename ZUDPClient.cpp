// Zone User Datagram Protocol Client

#include <iostream>
#include <cstring>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed." << std::endl;
        return 1;
    }

    SOCKET sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == INVALID_SOCKET) {
        std::cerr << "Failed to create socket." << std::endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    const char* message = "Message recieved, sent from server.";

    std::cout << "Client connected." << std::endl;
    sendto(sockfd, message, strlen(message), 0, (struct sockaddr*)&serverAddr, sizeof(serverAddr));

    std::string input;
    char buffer[1024];
    int addrLen = sizeof(serverAddr);

    std::cout << "ZUDPClient. 'quit' to exit." << std::endl;
    while (true) {
        std::getline(std::cin, input);

        if (input == "quit") break;

        sendto(sockfd, input.c_str(), input.length(), 0, (struct sockaddr*)&serverAddr, sizeof(serverAddr));

        int bytesRecieved = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0, (struct sockaddr*)&serverAddr, &addrLen);
        if (bytesRecieved > 0) {
            buffer[bytesRecieved] = '\0';
            std::cout << "Server replied: " << buffer << std::endl;
        }
    }

    closesocket(sockfd);
    WSACleanup();
    return 0;
}
