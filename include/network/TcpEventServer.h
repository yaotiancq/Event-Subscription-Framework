#pragma once
#include <thread>
#include <atomic>
#include <string>

class EventCenter;

class TcpEventServer {
public:
    TcpEventServer(EventCenter& ec);
    ~TcpEventServer();

    void start(int port);
    void stop();

private:
    void run(int port);
    void parseAndPublish(const std::string& json_str);

    EventCenter& eventCenter_;
    std::thread server_thread_;
    std::atomic<bool> running_{false};
};
