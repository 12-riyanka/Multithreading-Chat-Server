#include <iostream>
#include <thread>
#include <unistd.h>
#include <arpa/inet.h>
#include <string.h>

void receiveMessages(int sock) {
    char buffer[1024];
    while (true) {
        memset(buffer, 0, sizeof(buffer));
        int bytes = recv(sock, buffer, sizeof(buffer), 0);
        if (bytes <= 0) break;
        std::cout << buffer << std::endl;
    }
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    connect(sock, (struct sockaddr*)&serverAddr, sizeof(serverAddr));

    std::thread(receiveMessages, sock).detach();

    std::string msg;
    while (std::getline(std::cin, msg)) {
        send(sock, msg.c_str(), msg.size(), 0);
    }

    close(sock);
    return 0;
}
