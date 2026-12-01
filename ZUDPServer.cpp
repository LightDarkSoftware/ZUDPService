// Zone User Datagram Protocol Server

#include <iostream>
#include <cstring>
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
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Failed to bind socket." << std::endl;
        closesocket(sockfd);
        WSACleanup();
        return 1;
    }

    std::cout << "ZUDPServer listening on port 8080." << std::endl;

    char buffer[1024];
    sockaddr_in clientAddr{};
    int addrLen = sizeof(clientAddr);

    while (true) {
        int bytesRecieved = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0, (struct sockaddr*)&clientAddr, &addrLen);
        if (bytesRecieved > 0) {
            buffer[bytesRecieved] = '\0';

            char clientIP[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &clientAddr.sin_addr, clientIP, INET_ADDRSTRLEN);
            int clientPort = ntohs(clientAddr.sin_port);

            std::cout << clientIP << ":" << clientPort << ": " << buffer << std::endl;

            const char* reply = "Message recieved, sent from server.";
            sendto(sockfd, reply, strlen(reply), 0, (struct sockaddr*)&clientAddr, addrLen);
        }
    }

    closesocket(sockfd);
    WSACleanup();
    return 0;
}
