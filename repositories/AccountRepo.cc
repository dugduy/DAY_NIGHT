#include "AccountRepo.h"

using namespace drogon;

AccountRepo& AccountRepo::instance() {
    static AccountRepo inst;
    return inst;
}

Task<std::optional<AccountEntity>> AccountRepo::getAccount(const std::string& username) {
    auto db = app().getDbClient();
    auto result = co_await db->execSqlCoro("SELECT username, nickname, avatar_url, bio FROM accounts WHERE username = ?;", username);
    
    if (result.empty()) co_return std::nullopt;

    auto row = result[0];
    co_return AccountEntity{
        row["username"].as<std::string>(),
        row["nickname"].as<std::string>(),
        row["avatar_url"].as<std::string>(),
        row["bio"].as<std::string>()
    };
}

Task<void> AccountRepo::upsertProfile(const AccountEntity& entity) {
    auto db = app().getDbClient();
    co_await db->execSqlCoro(
        "INSERT INTO accounts (username, nickname, avatar_url, bio, created_at) "
        "VALUES (?, ?, ?, ?, strftime('%s','now')) "
        "ON CONFLICT(username) DO UPDATE SET "
        "nickname = excluded.nickname, avatar_url = excluded.avatar_url, bio = excluded.bio;",
        entity.username, entity.nickname, entity.avatarUrl, entity.bio
    );
}