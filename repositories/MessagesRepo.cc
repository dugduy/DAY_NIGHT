#include "MessagesRepo.h"
#include <drogon/drogon.h>
#include <limits>

using namespace drogon;

MessagesRepo& MessagesRepo::instance()
{
    static MessagesRepo inst;
    return inst;
}

Task<uint64_t> MessagesRepo::insertMessage(
    const std::string& room,
    const Message& msg
)
{
    auto db = app().getDbClient();
    static const std::string sql =
        "INSERT INTO messages (room, sendername, content, timestamp) "
        "VALUES (?, ?, ?, ?);";

    auto result = co_await db->execSqlCoro(
        sql,
        room,
        msg.sendername,
        msg.content,
        static_cast<int64_t>(msg.timestamp)
    );

    co_return result.insertId();
}

Task<std::vector<Message>> MessagesRepo::getMessagesBefore(
    const std::string& room,
    uint64_t beforeId,
    uint64_t limit
)
{
    std::vector<Message> messages;
    if (limit == 0) co_return messages;

    auto db = app().getDbClient();

    // Sử dụng toán tử < beforeId để lấy các tin nhắn cũ hơn
    // Sắp xếp DESC để lấy những tin nhắn mới nhất trong khoảng đó trước
    static const std::string sql =
        "SELECT id, sendername, content, timestamp "
        "FROM messages "
        "WHERE room = ? AND id < ? "
        "ORDER BY id DESC "
        "LIMIT ?;";

    auto result = co_await db->execSqlCoro(
        sql,
        room,
        static_cast<int64_t>(beforeId),
        static_cast<int64_t>(limit)
    );

    messages.reserve(result.size());
    for (const auto& row : result)
    {
        Message msg;
        msg.id = static_cast<uint64_t>(row["id"].as<int64_t>());
        msg.sendername = row["sendername"].as<std::string>();
        msg.content = row["content"].as<std::string>();
        msg.timestamp = static_cast<uint64_t>(row["timestamp"].as<int64_t>());
        messages.emplace_back(std::move(msg));
    }

    co_return messages;
}