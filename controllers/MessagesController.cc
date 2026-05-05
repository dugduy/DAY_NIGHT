#include "MessagesController.h"
#include "../services/ChatService.h"
#include <drogon/HttpResponse.h>

using namespace drogon;

namespace {
    HttpResponsePtr makeError(const std::string& msg, HttpStatusCode code = k400BadRequest) {
        Json::Value err;
        err["error"] = msg;
        auto resp = HttpResponse::newHttpJsonResponse(err);
        resp->setStatusCode(code);
        return resp;
    }
}

Task<HttpResponsePtr> MessagesController::sendMessage(const HttpRequestPtr req) {
    auto jsonPtr = req->getJsonObject();
    if (!jsonPtr) co_return makeError("Invalid JSON");

    std::string room = (*jsonPtr)["room"].asString();
    std::string content = (*jsonPtr)["content"].asString();
    std::string username = req->getAttributes()->get<std::string>("username");

    if (room.empty() || content.empty()) co_return makeError("Missing room or content");

    bool success = co_await ChatService::instance().sendMessage(username, room, content);
    
    Json::Value res;
    res["status"] = success ? "ok" : "error";
    co_return HttpResponse::newHttpJsonResponse(res);
}

Task<HttpResponsePtr> MessagesController::getHistory(const HttpRequestPtr req) {
    auto room = req->getParameter("room");
    auto limitStr = req->getParameter("limit");
    auto beforeIdStr = req->getParameter("before_id"); // Contract mới dùng before_id

    if (room.empty()) co_return makeError("Missing room");

    uint64_t limit = limitStr.empty() ? 20 : std::stoull(limitStr);
    uint64_t beforeId = beforeIdStr.empty() ? 0 : std::stoull(beforeIdStr);

    auto messages = co_await ChatService::instance().getHistory(room, beforeId, limit);

    Json::Value res;
    Json::Value arr(Json::arrayValue);
    for (const auto& msg : messages) {
        Json::Value obj;
        obj["id"] = Json::UInt64(msg.id);
        obj["room"] = room;
        obj["sender"] = msg.sendername;
        obj["content"] = msg.content;
        obj["createdAt"] = Json::UInt64(msg.timestamp);
        arr.append(std::move(obj));
    }
    res["messages"] = arr;
    co_return HttpResponse::newHttpJsonResponse(res);
}