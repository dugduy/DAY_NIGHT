#pragma once
#include <drogon/drogon.h>
#include <optional>
#include <string>

// Cấu trúc dữ liệu khớp với DB
struct AccountEntity {
    std::string username;
    std::string nickname;
    std::string avatarUrl;
    std::string bio;
};

class AccountRepo {
public:
    static AccountRepo& instance();
    drogon::Task<std::optional<AccountEntity>> getAccount(const std::string& username);
    drogon::Task<void> upsertProfile(const AccountEntity& entity);
private:
    AccountRepo() = default;
};