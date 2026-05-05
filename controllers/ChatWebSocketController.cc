#include "ChatWebSocketController.h"
#include "WsContext.h"
#include "../services/AccountConnectionService.h"
#include "../services/ChatService.h"
#include <json/json.h>

void ChatWebSocketController::handleNewConnection(const drogon::HttpRequestPtr& req, 
                                                  const drogon::WebSocketConnectionPtr& conn) 
{
    auto username = req->getAttributes()->get<std::string>("username");
    if (username.empty()) {
        conn->forceClose();
        return;
    }

    auto context = std::make_shared<WsContext>();
    context->username = username;
    conn->setContext(context);

    // Đăng ký kết nối vào service quản lý tập trung
    AccountConnectionService::instance().addConnection(username, conn);
}

void ChatWebSocketController::handleConnectionClosed(const drogon::WebSocketConnectionPtr& conn) 
{
    auto context = conn->getContext<WsContext>();
    if (context) {
        AccountConnectionService::instance().removeConnection(context->username, conn);
    }
}

void ChatWebSocketController::handleNewMessage(const drogon::WebSocketConnectionPtr& conn, 
                                               std::string&& message, 
                                               const drogon::WebSocketMessageType& type) 
{
    if (type != drogon::WebSocketMessageType::Text) return;

    auto context = conn->getContext<WsContext>();
    if (!context) return;

    Json::Value json;
    Json::Reader reader;
    if (reader.parse(message, json)) {
        // Mapping theo Contract: Client gửi { "type": "SEND_MESSAGE", "data": { "room": "...", "content": "..." } }
        if (json["type"].asString() == "SEND_MESSAGE") {
            auto data = json["data"];
            std::string room = data["room"].asString();
            std::string content = data["content"].asString();
            
            // Đẩy toàn bộ logic xử lý xuống ChatService
            drogon::async_run([sender = context->username, room, content]() -> drogon::Task<> {
                co_await ChatService::instance().sendMessage(sender, room, content);
                co_return;
            });
        }
    }
}