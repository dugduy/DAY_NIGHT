#include "AccountController.h"

using namespace drogon;

static std::string getAuthenticatedUser(const HttpRequestPtr &req) {
    auto &attr = *req->getAttributes();
    return attr.find("username") ? attr.get<std::string>("username") : "";
}

Task<HttpResponsePtr> AccountController::getMe(HttpRequestPtr req) {
    std::string username = getAuthenticatedUser(req);
    if (username.empty()) {
        Json::Value err;
        err["error"] = "Unauthorized";
        auto resp = HttpResponse::newHttpJsonResponse(err);
        resp->setStatusCode(k401Unauthorized);
        co_return resp;
    }

    auto profile = co_await AccountManagementService::instance().getAccountProfile(username);

    Json::Value ret;
    ret["username"] = username;
    ret["nickname"] = profile ? profile->nickname : "";
    ret["avatarUrl"] = profile ? profile->avatarUrl : "";
    ret["bio"] = profile ? profile->bio : "";

    co_return HttpResponse::newHttpJsonResponse(ret);
}

Task<HttpResponsePtr> AccountController::getUserProfile(HttpRequestPtr req, std::string username) {
    auto profile = co_await AccountManagementService::instance().getAccountProfile(username);

    if (!profile) {
        Json::Value err;
        err["error"] = "User not found";
        auto resp = HttpResponse::newHttpJsonResponse(err);
        resp->setStatusCode(k404NotFound);
        co_return resp;
    }

    Json::Value ret;
    ret["username"] = username;
    ret["nickname"] = profile->nickname;
    ret["avatarUrl"] = profile->avatarUrl;
    ret["bio"] = profile->bio;

    co_return HttpResponse::newHttpJsonResponse(ret);
}

Task<HttpResponsePtr> AccountController::updateProfile(HttpRequestPtr req) {
    std::string username = getAuthenticatedUser(req);

    if (username.empty()) {
        Json::Value err;
        err["error"] = "Unauthorized";
        auto resp = HttpResponse::newHttpJsonResponse(err);
        resp->setStatusCode(k401Unauthorized);
        co_return resp;
    }

    auto json = req->getJsonObject();
    if (!json)
        co_return HttpResponse::newHttpResponse(k400BadRequest, CT_TEXT_PLAIN);

    AccountDTO dto;
    dto.username = username;
    dto.nickname = (*json).get("nickname", "").asString();
    dto.avatarUrl = (*json).get("avatarUrl", "").asString();
    dto.bio = (*json).get("bio", "").asString();

    co_await AccountManagementService::instance().updateAccountProfile(dto);

    Json::Value ret;
    ret["status"] = "ok";

    co_return HttpResponse::newHttpJsonResponse(ret);
}

Task<HttpResponsePtr> AccountController::joinRoom(HttpRequestPtr req) {
    std::string username = getAuthenticatedUser(req);
    auto json = req->getJsonObject();

    if (username.empty()) {
        Json::Value err;
        err["error"] = "Unauthorized";
        auto resp = HttpResponse::newHttpJsonResponse(err);
        resp->setStatusCode(k401Unauthorized);
        co_return resp;
    }

    if (!json || !(*json)["room"].isString())
        co_return HttpResponse::newHttpResponse(k400BadRequest, CT_TEXT_PLAIN);

    co_await AccountManagementService::instance()
        .addUserToRoom(username, (*json)["room"].asString());

    Json::Value ret;
    ret["status"] = "ok";

    co_return HttpResponse::newHttpJsonResponse(ret);
}

Task<HttpResponsePtr> AccountController::leaveRoom(HttpRequestPtr req) {
    std::string username = getAuthenticatedUser(req);
    auto json = req->getJsonObject();

    if (username.empty()) {
        Json::Value err;
        err["error"] = "Unauthorized";
        auto resp = HttpResponse::newHttpJsonResponse(err);
        resp->setStatusCode(k401Unauthorized);
        co_return resp;
    }

    if (!json || !(*json)["room"].isString())
        co_return HttpResponse::newHttpResponse(k400BadRequest, CT_TEXT_PLAIN);

    co_await AccountManagementService::instance()
        .removeUserFromRoom(username, (*json)["room"].asString());

    Json::Value ret;
    ret["status"] = "ok";

    co_return HttpResponse::newHttpJsonResponse(ret);
}

Task<HttpResponsePtr> AccountController::getMyRooms(HttpRequestPtr req) {
    std::string username = getAuthenticatedUser(req);

    if (username.empty()) {
        Json::Value err;
        err["error"] = "Unauthorized";
        auto resp = HttpResponse::newHttpJsonResponse(err);
        resp->setStatusCode(k401Unauthorized);
        co_return resp;
    }

    auto rooms = co_await AccountManagementService::instance().getRoomsOfUser(username);

    Json::Value ret;
    Json::Value arr(Json::arrayValue);

    for (const auto &r : rooms)
        arr.append(r);

    ret["rooms"] = arr;

    co_return HttpResponse::newHttpJsonResponse(ret);
}

Task<HttpResponsePtr> AccountController::getRoomMembers(HttpRequestPtr req) {
    std::string room = req->getParameter("room");

    if (room.empty())
        co_return HttpResponse::newHttpResponse(k400BadRequest, CT_TEXT_PLAIN);

    auto members = co_await AccountManagementService::instance().getUsersInRoom(room);

    //LOG_INFO<<"lol "<<req->attributes()->get<std::string>("username");

    Json::Value ret;
    Json::Value arr(Json::arrayValue);

    for (const auto &m : members)
        arr.append(m);

    ret["members"] = arr;

    co_return HttpResponse::newHttpJsonResponse(ret);
}