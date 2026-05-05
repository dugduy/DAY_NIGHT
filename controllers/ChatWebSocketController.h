#pragma once
#include <drogon/WebSocketController.h>
#include <string>

class ChatWebSocketController 
    : public drogon::WebSocketController<ChatWebSocketController>
{
public:
    void handleNewConnection(const drogon::HttpRequestPtr& req,
                             const drogon::WebSocketConnectionPtr& conn) override;

    void handleConnectionClosed(const drogon::WebSocketConnectionPtr& conn) override;

    void handleNewMessage(const drogon::WebSocketConnectionPtr& conn,
                          std::string&& message,
                          const drogon::WebSocketMessageType& type) override;

    WS_PATH_LIST_BEGIN
        // Filter "AuthFilter" sẽ gán "username" vào Attributes
        WS_PATH_ADD("/chatting", drogon::Get, "AuthFilter");
    WS_PATH_LIST_END
};