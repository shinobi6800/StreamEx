#include "StreamCore.hpp"

StreamClientCore::StreamClientCore(const std::string& host, int port)
    : socket_(io_context_) {
    tcp::resolver resolver(io_context_);
    boost::asio::connect(socket_, resolver.resolve(host, std::to_string(port)));
    logInfo("Connected to server " + host + ":" + std::to_string(port));
}

StreamClientCore::~StreamClientCore() {
    stop();
}

void StreamClientCore::send(const std::string& message) {
    std::lock_guard<std::mutex> lock(write_mutex_);
    boost::asio::write(socket_, boost::asio::buffer(message));
}

void StreamClientCore::startReceiving() {
    if (started_.exchange(true)) {
        return;
    }

    receiving_ = true;
    receive_thread_ = std::thread([this]() {
        receiveLoop();
    });
}

void StreamClientCore::stop() {
    receiving_ = false;
    boost::system::error_code ec;
    socket_.shutdown(tcp::socket::shutdown_both, ec);
    socket_.close(ec);
    if (receive_thread_.joinable()) {
        receive_thread_.join();
    }
}

void StreamClientCore::receiveLoop() {
    try {
        char buf[4096];
        while (receiving_) {
            boost::system::error_code ec;
            const auto len = socket_.read_some(boost::asio::buffer(buf), ec);
            if (ec) {
                break;
            }
            std::cout << "[Client] Received: " << std::string(buf, len) << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "[Client] Exception: " << e.what() << std::endl;
    }
    receiving_ = false;
}
