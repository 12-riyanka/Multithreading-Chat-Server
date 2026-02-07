#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <algorithm>
#include <unistd.h>
#include <arpa/inet.h>
#include <string.h>

std::vector<int> clients;
std::mutex mtx;

void broadcastMessage(const std::string& msg, int senderFd) {
    std::lock_guard<std::mutex> lock(mtx);
    for (int client : clients) {
        if (client != senderFd) {
            send(client, msg.c_str(), msg.size(), 0);
        }
    }
}

void handleClient(int clientFd) {
    char buffer[1024];

    while (true) {
        memset(buffer, 0, sizeof(buffer));
        int bytes = recv(clientFd, buffer, sizeof(buffer), 0);
        if (bytes <= 0) break;

        broadcastMessage(buffer, clientFd);
    }

    close(clientFd);
    std::lock_guard<std::mutex> lock(mtx);
    clients.erase(std::remove(clients.begin(), clients.end(), clientFd), clients.end());
}

int main() {
    int serverFd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(8080);

    bind(serverFd, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverFd, 5);

    std::cout << "Server running on port 8080\n";

    while (true) {
        int clientFd = accept(serverFd, nullptr, nullptr);
        {
            std::lock_guard<std::mutex> lock(mtx);
            clients.push_back(clientFd);
        }
        std::thread(handleClient, clientFd).detach();
    }

    close(serverFd);
    return 0;
}
