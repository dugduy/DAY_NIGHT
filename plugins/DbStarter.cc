#include "DbStarter.h"
#include <drogon/drogon.h>

using namespace drogon;

void DbStarter::initAndStart(const Json::Value &config)
{
    auto db = app().getDbClient();

    // 1. Tạo bảng messages để lưu trữ lịch sử chat
    // Sử dụng INTEGER cho timestamp để lưu Unix epoch, tối ưu cho việc so sánh
    db->execSqlSync(R"(
        CREATE TABLE IF NOT EXISTS messages (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            room TEXT NOT NULL,
            sendername TEXT NOT NULL,
            content TEXT NOT NULL,
            timestamp INTEGER NOT NULL
        );
    )");

    // 2. Index để query nhanh theo room và sắp xếp theo thời gian giảm dần
    // Giúp ChatService lấy 'N tin nhắn mới nhất' hiệu quả hơn
    db->execSqlSync(R"(
        CREATE INDEX IF NOT EXISTS idx_room_timestamp
        ON messages(room, timestamp DESC);
    )");

    // 3. Tạo bảng liên kết User <-> Room (Persistent Membership)
    // Primary key gồm cả 2 trường để tránh bản ghi trùng lặp
    db->execSqlSync(R"(
        CREATE TABLE IF NOT EXISTS accounts_link_rooms (
            username TEXT NOT NULL,
            room     TEXT NOT NULL,
            PRIMARY KEY (username, room)
        );
    )");

    // 4. Index phụ cho chiều ngược lại (Tùy chọn nhưng nên có)
    // Giúp tìm nhanh các user trong 1 phòng (đã có PK hỗ trợ) 
    // và tìm nhanh các phòng của 1 user.
    db->execSqlSync(R"(
        CREATE INDEX IF NOT EXISTS idx_username_link 
        ON accounts_link_rooms(username);
    )");

    // Thêm vào DbStarter::initAndStart
db->execSqlSync(R"(
    CREATE TABLE IF NOT EXISTS accounts (
        username TEXT PRIMARY KEY,
        nickname TEXT,
        avatar_url TEXT,
        bio TEXT,
        created_at INTEGER NOT NULL
    );
)");

    LOG_INFO << "[DbStarter] SQLite Schema initialized successfully.";
}

void DbStarter::shutdown()
{
    LOG_INFO << "[DbStarter] shutdown.";
}