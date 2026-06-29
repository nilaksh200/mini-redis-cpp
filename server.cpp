#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>
#include "lru_cache.h"
#include "command_parser.h"
#include <thread>
#include <mutex>

#define DEFAULT_PORT 7070
#define DEFAULT_BUFLEN 512
#define CACHE_CAPACITY 256
std::mutex cacheMutex;

void handleClient(SOCKET clientSocket, LRUCache& cache) {
    char recvbuf[DEFAULT_BUFLEN];
    int recvResult;

    while (true) {
        recvResult = recv(clientSocket, recvbuf, DEFAULT_BUFLEN - 1, 0);
        if (recvResult > 0) {
            recvbuf[recvResult] = '\0';
            std::string input(recvbuf);

            while (!input.empty() && (input.back() == '\n' || input.back() == '\r')) {
                input.pop_back();
            }

            if (input.empty()) continue;

            ParsedCommand cmd = parseCommand(input);

            // Lock the mutex before touching the shared cache
            std::string response;
            {
                std::lock_guard<std::mutex> lock(cacheMutex);
                response = executeCommand(cmd, cache);
            }
            response += "\n";

            send(clientSocket, response.c_str(), (int)response.size(), 0);
        } else {
            break;
        }
    }

    std::cout << "Client disconnected." << std::endl;
    closesocket(clientSocket);
}

int main() {
    // Initialize Winsock2
    WSADATA wsaData;
    int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (iResult != 0) {
        std::cerr << "WSAStartup failed: " << iResult << std::endl;
        return 1;
    }

    // Create a TCP socket
    SOCKET listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listenSocket == INVALID_SOCKET) {
        std::cerr << "socket failed: " << WSAGetLastError() << std::endl;
        WSACleanup();
        return 1;
    }

    // Bind socket to localhost on port 7070
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serverAddr.sin_port = htons(DEFAULT_PORT);

    iResult = bind(listenSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    if (iResult == SOCKET_ERROR) {
        std::cerr << "bind failed: " << WSAGetLastError() << std::endl;
        closesocket(listenSocket);
        WSACleanup();
        return 1;
    }

    // Start listening for incoming connections
    iResult = listen(listenSocket, SOMAXCONN);
    if (iResult == SOCKET_ERROR) {
        std::cerr << "listen failed: " << WSAGetLastError() << std::endl;
        closesocket(listenSocket);
        WSACleanup();
        return 1;
    }

    std::cout << "Listening on port " << DEFAULT_PORT << std::endl;

    // Create the LRU cache with capacity 256
    LRUCache cache(CACHE_CAPACITY);

        // Accept loop: wait for client connections
    while (true) {
        SOCKET clientSocket = accept(listenSocket, NULL, NULL);
        if (clientSocket == INVALID_SOCKET) {
            std::cerr << "accept failed: " << WSAGetLastError() << std::endl;
            continue;
        }

        std::cout << "Client connected." << std::endl;

               std::cout << "Client connected." << std::endl;
        std::thread(handleClient, clientSocket, std::ref(cache)).detach();
    }

    // Cleanup (unreachable in infinite loop, but good practice)
    closesocket(listenSocket);
    WSACleanup();
    return 0;
}