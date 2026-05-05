#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <drogon/utils/coroutine.h>

// =========================
// Data Model
// =========================
struct Message
{
    uint64_t id;
    std::string sendername;
    std::string content;
    uint64_t timestamp; // epoch ms
};

// =========================
// Repository
// =========================
class MessagesRepo
{
public:
    static MessagesRepo& instance();

    // Insert a message into DB
    // Return: inserted message id
    drogon::Task<uint64_t> insertMessage(
        const std::string& room,
        const Message& msg
    );

    // Get older messages (cursor-based pagination)
    // beforeId: fetch messages with id < beforeId
    // limit : number of messages to fetch
    drogon::Task<std::vector<Message>> getMessagesBefore(
        const std::string& room,
        uint64_t beforeId,
        uint64_t limit
    );

private:
    MessagesRepo() = default;
};