#pragma once

#include "StreamCommon.hpp"

#include <atomic>
#include <vector>

class StreamServerCore {
public:
    explicit StreamServerCore(int port);
    ~StreamServerCore();

    void start();
    void stop();
    void broadcast(const std::string& message);

private:
    boost::asio::io_context io_context_;
    tcp::acceptor acceptor_;
    std::mutex sessions_mutex_;
    std::vector<std::shared_ptr<StreamSession>> sessions_;
    std::atomic<bool> running_{false};
    std::atomic<bool> started_{false};
    std::thread accept_thread_;

    void acceptLoop();
};

class StreamClientCore {
public:
    StreamClientCore(const std::string& host, int port);
    ~StreamClientCore();

    void send(const std::string& message);
    void startReceiving();
    void stop();

private:
    boost::asio::io_context io_context_;
    tcp::socket socket_;
    std::mutex write_mutex_;
    std::atomic<bool> receiving_{false};
    std::atomic<bool> started_{false};
    std::thread receive_thread_;

    void receiveLoop();
};
