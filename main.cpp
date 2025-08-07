#include "EventCenter.h"
#include <thread>
#include <iostream>
#include "Modules/LoggerModule.h"
#include "Modules/UploaderModule.h"
#include "Modules/SecurityModule.h"
#include "Modules/FileLogger.h"
#include "network/TcpEventServer.h"

int main() {
    // 创建事件总线
    EventCenter ec;

    // 启动远程事件服务器
    TcpEventServer server(ec);
    server.start(8080);  // 支持远程订阅事件

    // 创建模块
    LoggerModule logger;
    UploaderModule uploader;
    SecurityModule security;
    FileLogger fileLogger("logs/system.log");

    // 注册模块到事件总线
    logger.registerTo(ec);
    security.registerTo(ec);
    fileLogger.registerTo(ec);

    // 本地模拟事件
    ec.loginBus.publish(UserLoginEvent{"yaotian"});

    std::thread t1([&]() {
        uploader.uploadFile(ec, "image.png");
    });

    std::thread t2([&]() {
        ec.errorBus.publish(ErrorEvent{"disk full"});
    });

    t1.join();
    t2.join();

    std::cout << "\n--- Unregistering LoggerModule ---\n\n";
    logger.unregisterFrom(ec);  // 模拟动态移除模块

    ec.loginBus.publish(UserLoginEvent{"alice"});
    ec.errorBus.publish(ErrorEvent{"unauthorized access"});
    uploader.uploadFile(ec, "screenshot.png");

    std::cout << "\n--- Local simulation complete ---\n";
    std::cout << "[System] Now waiting for remote events on port 8080...\n";
    std::cout << "[System] You can send JSON events using: \n";
    std::cout << R"(    echo '{"type":"UserLogin","username":"bob"}' | nc localhost 8080)" << "\n\n";
    std::cout << "[System] Press Enter to exit...\n";

    std::cin.get();  // 等待用户输入，确保 TCP 服务器继续接收

    std::cout << "\n[System] Shutting down...\n";
    server.stop();  // ✅ 安全关闭后台线程
    std::cout << "[System] Done.\n";

    return 0;
}

