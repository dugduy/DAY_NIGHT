#include "AuthRepo.h"
#include <drogon/drogon.h>

using namespace drogon;

/**
 * @brief Khởi tạo schema database.
 * Sử dụng IF NOT EXISTS để đảm bảo tính an toàn khi khởi chạy nhiều lần.
 */
// AuthRepo.cc
void AuthRepo::init() {
    auto db = app().getDbClient();
    
    // Dùng execSql chặn để khởi tạo DB ngay khi bắt đầu
        db->execSqlSync(
            "CREATE TABLE IF NOT EXISTS credentials ("
            "username TEXT PRIMARY KEY, "
            "password TEXT NOT NULL);"
        );

        db->execSqlSync(
            "CREATE TABLE IF NOT EXISTS sessions ("
            "token TEXT PRIMARY KEY, "
            "username TEXT NOT NULL, "
            "expire_at TIMESTAMP NOT NULL);"
        );
}
Task<std::optional<std::string>> AuthRepo::login(std::string username, std::string password) {
    auto db = app().getDbClient();
    
    // Kiểm tra thông tin đăng nhập
    auto result = co_await db->execSqlCoro(
        "SELECT username FROM credentials WHERE username = $1 AND password = $2",
        username, password
    );

    if (result.empty()) {
        co_return std::nullopt;
    }

    // Tạo session token (giả định logic tạo UUID đơn giản)
    std::string token = utils::getUuid();
    
    // Lưu session vào DB, expire sau 7 ngày
    co_await db->execSqlCoro(
        "INSERT INTO sessions (token, username, expire_at) "
        "VALUES ($1, $2, datetime('now', '+30 day'))",
        token, username
    );

    co_return token;
}

Task<std::optional<std::string>> AuthRepo::getUserByToken(std::string token) {
    auto db = app().getDbClient();
    
    auto result = co_await db->execSqlCoro(
        "SELECT username FROM sessions WHERE token = $1 AND expire_at > datetime('now')",
        token
    );

    if (result.empty()) {
        co_return std::nullopt;
    }

    co_return result[0]["username"].as<std::string>();
}

Task<bool> AuthRepo::insertUser(std::string username, std::string password) {
    auto db = app().getDbClient();
    try {
        co_await db->execSqlCoro(
            "INSERT INTO credentials (username, password) VALUES ($1, $2)",
            username, password
        );
        co_return true;
    } catch (const std::exception& e) {
        //LOG_ERROR << "Insert user failed: " << e.what();
        co_return false;
    }
}

Task<bool> AuthRepo::deleteUser(std::string username) {
    auto db = app().getDbClient();
    // Xóa cả credentials và các session liên quan
    co_await db->execSqlCoro("DELETE FROM sessions WHERE username = $1", username);
    auto result = co_await db->execSqlCoro("DELETE FROM credentials WHERE username = $1", username);
    
    co_return result.affectedRows() > 0;
}

Task<bool> AuthRepo::updatePassword(std::string username, std::string password) {
    auto db = app().getDbClient();
    auto result = co_await db->execSqlCoro(
        "UPDATE credentials SET password = $1 WHERE username = $2",
        password, username
    );
    co_return result.affectedRows() > 0;
}

Task<bool> AuthRepo::invalidateSession(std::string token) {
    auto db = app().getDbClient();
    auto result = co_await db->execSqlCoro("DELETE FROM sessions WHERE token = $1", token);
    co_return result.affectedRows() > 0;
}

Task<int> AuthRepo::invalidateAllSessions(std::string username) {
    auto db = app().getDbClient();
    auto result = co_await db->execSqlCoro("DELETE FROM sessions WHERE username = $1", username);
    co_return static_cast<int>(result.affectedRows());
}

Task<std::vector<std::string>> AuthRepo::getSessionByUser(std::string username) {
    auto db = app().getDbClient();
    auto result = co_await db->execSqlCoro(
        "SELECT token FROM sessions WHERE username = $1 AND expire_at > datetime('now')",
        username
    );

    std::vector<std::string> tokens;
    for (const auto& row : result) {
        tokens.push_back(row["token"].as<std::string>());
    }
    co_return tokens;
}