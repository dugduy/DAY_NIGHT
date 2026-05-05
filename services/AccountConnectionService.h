#pragma once
#include <drogon/WebSocketConnection.h>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <shared_mutex>

class AccountConnectionService
{
public:
    static AccountConnectionService& instance();

    // Quản lý vòng đời (Gọi từ Controller)
    void addConnection(const std::string& username, const drogon::WebSocketConnectionPtr& conn);
    void removeConnection(const std::string& username, const drogon::WebSocketConnectionPtr& conn);

    // Truy vấn trạng thái
    bool isOnline(const std::string& username);

    // Gửi tin nhắn (Abstraction layer)
    void sendToUser(const std::string& username, const std::string& payload);
    void broadcastToUsers(const std::vector<std::string>& usernames, const std::string& payload);

private:
    AccountConnectionService() = default;
    mutable std::shared_mutex mutex_;
    std::unordered_map<std::string, std::unordered_set<drogon::WebSocketConnectionPtr>> userConnections_;
};