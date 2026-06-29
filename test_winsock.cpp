#include <winsock2.h>
#include <iostream>

int main() {
    // Initialize the Winsock2 library
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result == 0) {
        std::cout << "Winsock2 initialized successfully!" << std::endl;
        WSACleanup();
    } else {
        std::cerr << "WSAStartup failed: " << result << std::endl;
    }
    return 0;
}