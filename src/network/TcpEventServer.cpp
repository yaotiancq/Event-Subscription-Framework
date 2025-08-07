#include "network/TcpEventServer.h"
#include "EventCenter.h"
#include "Events.h"
#include "third_party/json.hpp"  // ✅ 使用本地路径版本

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <iostream>

using json = nlohmann::json;

TcpEventServer::TcpEventServer(EventCenter& ec)
    : eventCenter_(ec) {}

TcpEventServer::~TcpEventServer() {
    stop();
}

void TcpEventServer::start(int port) {
    if (running_) return;
    running_ = true;
    server_thread_ = std::thread(&TcpEventServer::run, this, port);
}

void TcpEventServer::stop() {
    if (!running_) return;
    running_ = false;
    if (server_thread_.joinable()) {
        server_thread_.join();
    }
}

void TcpEventServer::run(int port) {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        std::cerr << "[TcpEventServer] Failed to create socket\n";
        return;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    if (bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        std::cerr << "[TcpEventServer] Bind failed\n";
        close(server_fd);
        return;
    }

    if (listen(server_fd, 5) < 0) {
        std::cerr << "[TcpEventServer] Listen failed\n";
        close(server_fd);
        return;
    }

    std::cout << "[TcpEventServer] Listening on port " << port << "...\n";

    while (running_) {
        sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
        if (client_fd < 0) {
            if (running_) {
                std::cerr << "[TcpEventServer] Accept failed\n";
            }
            continue;
        }

        char buffer[1024] = {0};
        ssize_t len = read(client_fd, buffer, sizeof(buffer) - 1);
        if (len > 0) {
            buffer[len] = '\0';
            std::string json_str(buffer);
            parseAndPublish(json_str);
        }

        close(client_fd);
    }

    close(server_fd);
}

void TcpEventServer::parseAndPublish(const std::string& json_str) {
    try {
        auto j = json::parse(json_str);
        std::string type = j["type"];

        if (type == "UserLogin") {
            UserLoginEvent e{ j["username"] };
            eventCenter_.loginBus.publish(e);
        } else if (type == "Error") {
            ErrorEvent e{ j["message"] };
            eventCenter_.errorBus.publish(e);
        } else if (type == "FileUpload") {
            FileUploadedEvent e{ j["filename"] };
            eventCenter_.uploadBus.publish(e);
        } else {
            std::cerr << "[TcpEventServer] Unknown event type: " << type << "\n";
        }
    } catch (const std::exception& ex) {
        std::cerr << "[TcpEventServer] JSON parse error: " << ex.what() << "\n";
    }
}

