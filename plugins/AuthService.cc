#include "AuthService.h"
#include <drogon/drogon.h>

using namespace drogon;

/**
 * @brief Khởi tạo Plugin. 
 * Tại đây chúng ta khởi tạo Repo và gọi hàm init của nó để setup DB.
 */
void AuthService::initAndStart(const Json::Value &config) {
    // Khởi tạo instance của Repo
    repo_ = std::make_unique<AuthRepo>();
        try {
            repo_->init();
            LOG_INFO << "AuthService: Repository initialized successfully.";
        } catch (const std::exception &e) {
            LOG_ERROR << "AuthService: Failed to init repository: " << e.what();
        }
}

void AuthService::shutdown() {
    LOG_INFO << "AuthService: Shutting down...";
    repo_.reset();
}

Task<std::optional<std::string>> AuthService::login(std::string username, std::string password) {
    // Logic nghiệp vụ bổ sung (nếu có) trước khi gọi repo
    // Ví dụ: kiểm tra format username hoặc mật khẩu
    co_return co_await repo_->login(username, password);
}

Task<std::optional<std::string>> AuthService::getUserByToken(std::string token) {
    if (token.empty()) {
        co_return std::nullopt;
    }
    co_return co_await repo_->getUserByToken(token);
}

Task<bool> AuthService::insertUser(std::string username, std::string password) {
    // Có thể thêm bước băm mật khẩu (hashing) ở đây trước khi đưa vào repo
    co_return co_await repo_->insertUser(username, password);
}

Task<bool> AuthService::deleteUser(std::string username) {
    co_return co_await repo_->deleteUser(username);
}

Task<bool> AuthService::updatePassword(std::string username, std::string password) {
    co_return co_await repo_->updatePassword(username, password);
}

Task<bool> AuthService::invalidateSession(std::string token) {
    co_return co_await repo_->invalidateSession(token);
}

Task<int> AuthService::invalidateAllSessions(std::string username) {
    co_return co_await repo_->invalidateAllSessions(username);
}

Task<std::vector<std::string>> AuthService::getSessionByUser(std::string username) {
    co_return co_await repo_->getSessionByUser(username);
}