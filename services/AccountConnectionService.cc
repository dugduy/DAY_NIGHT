#include "AccountConnectionService.h"

AccountConnectionService& AccountConnectionService::instance() {
    static AccountConnectionService inst;
    return inst;
}

void AccountConnectionService::addConnection(const std::string& username, const drogon::WebSocketConnectionPtr& conn) {
    std::unique_lock lock(mutex_);
    userConnections_[username].insert(conn);
}

void AccountConnectionService::removeConnection(const std::string& username, const drogon::WebSocketConnectionPtr& conn) {
    std::unique_lock lock(mutex_);
    auto it = userConnections_.find(username);
    if (it != userConnections_.end()) {
        it->second.erase(conn);
        if (it->second.empty()) userConnections_.erase(it);
    }
}

bool AccountConnectionService::isOnline(const std::string& username) {
    std::shared_lock lock(mutex_);
    auto it = userConnections_.find(username);
    return (it != userConnections_.end() && !it->second.empty());
}

void AccountConnectionService::sendToUser(const std::string& username, const std::string& payload) {
    std::shared_lock lock(mutex_);
    auto it = userConnections_.find(username);
    if (it != userConnections_.end()) {
        for (const auto& conn : it->second) {
            conn->send(payload);
        }
    }
}

void AccountConnectionService::broadcastToUsers(const std::vector<std::string>& usernames, const std::string& payload) {
    // Tối ưu: Chỉ lock một lần để duyệt danh sách
    std::shared_lock lock(mutex_);
    for (const auto& user : usernames) {
        auto it = userConnections_.find(user);
        if (it != userConnections_.end()) {
            for (const auto& conn : it->second) {
                conn->send(payload);
            }
        }
    }
}