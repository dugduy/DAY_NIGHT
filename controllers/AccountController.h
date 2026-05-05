#pragma once

#include <drogon/HttpController.h>
#include <drogon/utils/coroutine.h>
#include <drogon/HttpFilter.h>
#include "../filters/AuthFilter.h"
#include "../services/AccountManagementService.h"

using namespace drogon;

class AccountController : public drogon::HttpController<AccountController>
{
public:
    METHOD_LIST_BEGIN
        // 3.1 Account & Identity
        ADD_METHOD_TO(AccountController::getMe, "/api/account/me", Get, "AuthFilter");
        ADD_METHOD_TO(AccountController::getUserProfile, "/api/users/profile/{username}", Get);
        ADD_METHOD_TO(AccountController::updateProfile, "/api/account/update", Post, "AuthFilter");
        
        // 3.2 Membership
        ADD_METHOD_TO(AccountController::joinRoom, "/api/rooms/join", Post, "AuthFilter");
        ADD_METHOD_TO(AccountController::leaveRoom, "/api/rooms/leave", Post, "AuthFilter");
        ADD_METHOD_TO(AccountController::getMyRooms, "/api/account/rooms", Get, "AuthFilter");
        ADD_METHOD_TO(AccountController::getRoomMembers, "/api/rooms/members", Get);
    METHOD_LIST_END

    // Identity & Profile APIs
    Task<HttpResponsePtr> getMe(HttpRequestPtr req);
    Task<HttpResponsePtr> getUserProfile(HttpRequestPtr req, std::string username);
    Task<HttpResponsePtr> updateProfile(HttpRequestPtr req);

    // Membership APIs
    Task<HttpResponsePtr> joinRoom(HttpRequestPtr req);
    Task<HttpResponsePtr> leaveRoom(HttpRequestPtr req);
    Task<HttpResponsePtr> getMyRooms(HttpRequestPtr req);
    Task<HttpResponsePtr> getRoomMembers(HttpRequestPtr req);
};