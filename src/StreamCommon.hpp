#pragma once

#include <boost/asio.hpp>
#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <thread>

using boost::asio::ip::tcp;

class StreamSession : public std::enable_shared_from_this<StreamSession> {
public:
    explicit StreamSession(tcp::socket socket)
        : socket_(std::move(socket)) {}

    void start() {
        auto self = shared_from_this();
        std::thread([self]() {
            self->readLoop();
        }).detach();
    }

    void send(const std::string& data) {
        std::lock_guard<std::mutex> lock(write_mutex_);
        boost::system::error_code ec;
        boost::asio::write(socket_, boost::asio::buffer(data), ec);
        if (ec) {
            std::cerr << "[StreamSession] Write error: " << ec.message() << std::endl;
        }
    }

    void close() {
        boost::system::error_code ec;
        socket_.shutdown(tcp::socket::shutdown_both, ec);
        socket_.close(ec);
    }

private:
    tcp::socket socket_;
    std::mutex write_mutex_;

    void readLoop() {
        try {
            char buf[4096];
            for (;;) {
                boost::system::error_code ec;
                const auto len = socket_.read_some(boost::asio::buffer(buf), ec);
                if (ec) {
                    break;
                }
                std::cout << "[StreamSession] Received: "
                          << std::string(buf, len) << std::endl;
            }
        } catch (const std::exception& e) {
            std::cerr << "[StreamSession] Exception: " << e.what() << std::endl;
        }
    }
};

inline void logInfo(const std::string& msg) {
    std::cout << "[StreamX] " << msg << std::endl;
}
