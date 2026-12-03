#include "StreamCore.hpp"

StreamServerCore::StreamServerCore(int port)
    : acceptor_(io_context_, tcp::endpoint(tcp::v4(), port)) {
    logInfo("Server listening on port " + std::to_string(port));
}

StreamServerCore::~StreamServerCore() {
    stop();
}

void StreamServerCore::start() {
    if (started_.exchange(true)) {
        return;
    }

    running_ = true;
    accept_thread_ = std::thread([this]() {
        acceptLoop();
    });
}

void StreamServerCore::stop() {
    if (!running_.exchange(false)) {
        return;
    }

    boost::system::error_code ec;
    acceptor_.close(ec);
    if (accept_thread_.joinable()) {
        accept_thread_.join();
    }

    std::vector<std::shared_ptr<StreamSession>> sessions;
    {
        std::lock_guard<std::mutex> lock(sessions_mutex_);
        sessions.swap(sessions_);
    }
    for (const auto& session : sessions) {
        session->close();
    }
}

void StreamServerCore::broadcast(const std::string& message) {
    std::vector<std::shared_ptr<StreamSession>> sessions;
    {
        std::lock_guard<std::mutex> lock(sessions_mutex_);
        sessions = sessions_;
    }
    for (const auto& session : sessions) {
        session->send(message);
    }
}

void StreamServerCore::acceptLoop() {
    while (running_) {
        tcp::socket socket(io_context_);
        boost::system::error_code ec;
        acceptor_.accept(socket, ec);
        if (ec) {
            if (running_) {
                std::cerr << "[StreamServer] Accept error: " << ec.message() << std::endl;
            }
            break;
        }

        auto session = std::make_shared<StreamSession>(std::move(socket));
        {
            std::lock_guard<std::mutex> lock(sessions_mutex_);
            if (!running_) {
                session->close();
                break;
            }
            sessions_.push_back(session);
        }
        session->start();
    }
}
