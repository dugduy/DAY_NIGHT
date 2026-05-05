#include "AuthController.h"

#include <drogon/drogon.h>
#include <drogon/HttpResponse.h>

#include "plugins/AuthService.h"

using namespace drogon;

namespace {
    inline HttpResponsePtr jsonOk()
    {
        Json::Value j;
        j["status"] = "ok";
        return HttpResponse::newHttpJsonResponse(j);
    }

    inline HttpResponsePtr jsonError(const std::string &msg)
    {
        Json::Value j;
        j["status"] = "error";
        j["message"] = msg;
        auto resp = HttpResponse::newHttpJsonResponse(j);
        resp->setStatusCode(k400BadRequest);
        return resp;
    }

    inline std::string getTokenFromCookie(const HttpRequestPtr &req)
    {
        return req->getCookie("token");
    }

    inline std::string getUsername(const HttpRequestPtr &req)
    {
        if (auto val = req->attributes()->find("username"))
        {
            return req->attributes()->get<std::string>("username");
        }
        return {};
    }
}

// ====================== REGISTER ======================
Task<HttpResponsePtr> AuthController::registerUser(HttpRequestPtr req)
{
    auto json = req->getJsonObject();
    if (!json || !(*json).isMember("username") || !(*json).isMember("password"))
        co_return jsonError("invalid payload");

    auto username = (*json)["username"].asString();
    auto password = (*json)["password"].asString();

    auto auth = app().getPlugin<AuthService>();

    bool ok = co_await auth->insertUser(username, password);
    if (!ok)
        co_return jsonError("register failed. username may be already existen");

    co_return jsonOk();
}

// ====================== LOGIN ======================
Task<HttpResponsePtr> AuthController::login(HttpRequestPtr req)
{
    auto json = req->getJsonObject();
    if (!json || !(*json).isMember("username") || !(*json).isMember("password"))
        co_return jsonError("invalid payload");

    auto username = (*json)["username"].asString();
    auto password = (*json)["password"].asString();

    auto auth = app().getPlugin<AuthService>();

    auto tokenOpt = co_await auth->login(username, password);
    if (!tokenOpt.has_value())
        co_return jsonError("invalid credentials");

    auto resp = jsonOk();

    drogon::Cookie cookie("token", tokenOpt.value());
    cookie.setPath("/");
    cookie.setHttpOnly(true);
    constexpr int ONE_MONTH = 60 * 60 * 24 * 30;
cookie.setMaxAge(ONE_MONTH);

    resp->addCookie(cookie);

    co_return resp;
}

// ====================== LOGOUT (CURRENT) ======================
Task<HttpResponsePtr> AuthController::logout(HttpRequestPtr req)
{
    auto auth = app().getPlugin<AuthService>();

    auto token = getTokenFromCookie(req);
    if (token.empty())
        co_return jsonError("missing token");

    co_await auth->invalidateSession(token);

    auto resp = jsonOk();

    drogon::Cookie cookie("token", "");
    cookie.setPath("/");
    cookie.setHttpOnly(true);
    cookie.setMaxAge(0); // delete

    resp->addCookie(cookie);

    co_return resp;
}

// ====================== LOGOUT ALL ======================
Task<HttpResponsePtr> AuthController::logoutAll(HttpRequestPtr req)
{
    auto auth = app().getPlugin<AuthService>();

    auto username = getUsername(req);
    if (username.empty())
        co_return jsonError("unauthorized");

    int count = co_await auth->invalidateAllSessions(username);

    Json::Value j;
    j["invalidated"] = count;

    auto resp = HttpResponse::newHttpJsonResponse(j);

    drogon::Cookie cookie("token", "");
    cookie.setPath("/");
    cookie.setHttpOnly(true);
    cookie.setMaxAge(0);

    resp->addCookie(cookie);

    co_return resp;
}

// ====================== GET SESSIONS ======================
Task<HttpResponsePtr> AuthController::getSessions(HttpRequestPtr req)
{
    auto auth = app().getPlugin<AuthService>();

    auto username = getUsername(req);
    if (username.empty())
        co_return jsonError("unauthorized");

    auto sessions = co_await auth->getSessionByUser(username);

    Json::Value j;
    j["sessions"] = Json::arrayValue;
    for (auto &s : sessions)
        j["sessions"].append(s);

    co_return HttpResponse::newHttpJsonResponse(j);
}

// ====================== CHANGE PASSWORD ======================
Task<HttpResponsePtr> AuthController::changePassword(HttpRequestPtr req)
{
    auto json = req->getJsonObject();
    if (!json || !(*json).isMember("newPassword"))
        co_return jsonError("invalid payload");

    auto newPassword = (*json)["newPassword"].asString();

    auto username = getUsername(req);
    if (username.empty())
        co_return jsonError("unauthorized");

    auto auth = app().getPlugin<AuthService>();

    bool ok = co_await auth->updatePassword(username, newPassword);
    if (!ok)
        co_return jsonError("update failed");

    co_return jsonOk();
}