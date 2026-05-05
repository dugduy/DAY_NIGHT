#pragma once
#include <drogon/utils/coroutine.h>
#include <string>
#include <vector>
#include "../repositories/MessagesRepo.h"

class ChatService 
{
public:
    static ChatService& instance();

    ChatService(const ChatService&) = delete;
    ChatService& operator=(const ChatService&) = delete;

    // Logic nghiệp vụ chính
    drogon::Task<bool> sendMessage(const std::string& sender, 
                                   const std::string& room, 
                                   const std::string& content);

    // Lấy lịch sử tin nhắn cũ hơn một ID cụ thể
    drogon::Task<std::vector<Message>> getHistory(const std::string& room, 
                                                  uint64_t beforeId, 
                                                  uint64_t limit);

private:
    ChatService() = default;
};