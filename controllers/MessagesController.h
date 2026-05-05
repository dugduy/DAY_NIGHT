#pragma once
#include <drogon/HttpController.h>
#include <drogon/utils/coroutine.h>

class MessagesController : public drogon::HttpController<MessagesController>
{
public:
    METHOD_LIST_BEGIN
        // 4.1 Send Message via HTTP
        ADD_METHOD_TO(MessagesController::sendMessage, "/api/messages/send", drogon::Post, "AuthFilter");
        // 4.2 Get History
        ADD_METHOD_TO(MessagesController::getHistory, "/api/messages/history", drogon::Get, "AuthFilter");
    METHOD_LIST_END

    drogon::Task<drogon::HttpResponsePtr> sendMessage(const drogon::HttpRequestPtr req);
    drogon::Task<drogon::HttpResponsePtr> getHistory(const drogon::HttpRequestPtr req);
};