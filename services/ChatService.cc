#include "ChatService.h"
#include "AccountManagementService.h"
#include "AccountConnectionService.h"
#include <json/json.h>
#include <chrono>
#include <limits>

ChatService& ChatService::instance() {
    static ChatService inst;
    return inst;
}

drogon::Task<bool> ChatService::sendMessage(const std::string& sender, 
                                           const std::string& room, 
                                           const std::string& content) 
{
    bool isInRoom = co_await AccountManagementService::instance().isUserInRoom(sender, room);
    if (!isInRoom) co_return false;

    Message msg;
    msg.sendername = sender;
    msg.content = content;
    msg.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
    
    msg.id = co_await MessagesRepo::instance().insertMessage(room, msg);

    Json::Value payload;
    payload["type"] = "NEW_MESSAGE";
    payload["room"] = room;
    payload["data"]["id"] = (Json::UInt64)msg.id;
    payload["data"]["sender"] = msg.sendername;
    payload["data"]["content"] = msg.content;
    payload["data"]["timestamp"] = (Json::UInt64)msg.timestamp;
    std::string jsonStr = payload.toStyledString();

    auto recipients = co_await AccountManagementService::instance().getUsersInRoom(room);
    AccountConnectionService::instance().broadcastToUsers(recipients, jsonStr);

    co_return true;
}

drogon::Task<std::vector<Message>> ChatService::getHistory(const std::string& room, 
                                                          uint64_t beforeId, 
                                                          uint64_t limit) {
    uint64_t safeLimit = (limit > 50) ? 50 : limit;
    
    // Nếu beforeId = 0 (không truyền), ta dùng giá trị max để lấy các tin nhắn mới nhất
    uint64_t effectiveBeforeId = (beforeId == 0) ? std::numeric_limits<int64_t>::max() : beforeId;

    co_return co_await MessagesRepo::instance().getMessagesBefore(room, effectiveBeforeId, safeLimit);
}