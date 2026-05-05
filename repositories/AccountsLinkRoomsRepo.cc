#include "AccountsLinkRoomsRepo.h"
#include <drogon/drogon.h>

using namespace drogon;

namespace {
orm::DbClientPtr getDb() {
    return app().getDbClient();
}
}

AccountsLinkRoomsRepo& AccountsLinkRoomsRepo::instance() {
    static AccountsLinkRoomsRepo inst;
    return inst;
}

// =========================
// INSERT
// =========================
drogon::Task<> AccountsLinkRoomsRepo::insert(const std::string& username,
                                             const std::string& room)
{
    auto db = getDb();

    // INSERT OR IGNORE để tránh duplicate crash
    co_await db->execSqlCoro(
        "INSERT OR IGNORE INTO accounts_link_rooms(username, room) VALUES(?, ?)",
        username,
        room
    );

    co_return;
}

// =========================
// REMOVE
// =========================
drogon::Task<> AccountsLinkRoomsRepo::remove(const std::string& username,
                                             const std::string& room)
{
    auto db = getDb();

    co_await db->execSqlCoro(
        "DELETE FROM accounts_link_rooms WHERE username = ? AND room = ?",
        username,
        room
    );

    co_return;
}

// =========================
// EXISTS
// =========================
drogon::Task<bool> AccountsLinkRoomsRepo::exists(const std::string& username,
                                                 const std::string& room)
{
    auto db = getDb();

    auto r = co_await db->execSqlCoro(
        "SELECT 1 FROM accounts_link_rooms WHERE username = ? AND room = ? LIMIT 1",
        username,
        room
    );

    co_return !r.empty();
}

// =========================
// GET ROOMS OF USER
// =========================
drogon::Task<std::vector<std::string>>
AccountsLinkRoomsRepo::getRooms(const std::string& username)
{
    auto db = getDb();

    auto r = co_await db->execSqlCoro(
        "SELECT room FROM accounts_link_rooms WHERE username = ?",
        username
    );

    std::vector<std::string> res;
    res.reserve(r.size());

    for (const auto& row : r)
        res.emplace_back(row["room"].as<std::string>());

    co_return res;
}

// =========================
// GET USERS IN ROOM
// =========================
drogon::Task<std::vector<std::string>>
AccountsLinkRoomsRepo::getUsers(const std::string& room)
{
    auto db = getDb();

    auto r = co_await db->execSqlCoro(
        "SELECT username FROM accounts_link_rooms WHERE room = ?",
        room
    );

    std::vector<std::string> res;
    res.reserve(r.size());

    for (const auto& row : r)
        res.emplace_back(row["username"].as<std::string>());

    co_return res;
}