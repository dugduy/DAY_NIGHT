#pragma once

#include <drogon/HttpController.h>

using namespace drogon;

class AuthController : public HttpController<AuthController>
{
public:
    METHOD_LIST_BEGIN

    // 2.0.1 Register
    ADD_METHOD_TO(AuthController::registerUser,
                  "/api/auth/register",
                  Post);

    // 2.0.2 Login
    ADD_METHOD_TO(AuthController::login,
                  "/api/auth/login",
                  Post);

    // 2.0.3 Logout (current session)
    ADD_METHOD_TO(AuthController::logout,
                  "/api/auth/logout",
                  Post,
                  "AuthFilter");

    // 2.0.4 Logout all sessions
    ADD_METHOD_TO(AuthController::logoutAll,
                  "/api/auth/logout_all",
                  Post,
                  "AuthFilter");

    // 2.0.5 Get my sessions
    ADD_METHOD_TO(AuthController::getSessions,
                  "/api/auth/sessions",
                  Get,
                  "AuthFilter");

    // 2.0.6 Change password
    ADD_METHOD_TO(AuthController::changePassword,
                  "/api/auth/password",
                  Post,
                  "AuthFilter");

    METHOD_LIST_END

    // handlers

    Task<HttpResponsePtr> registerUser(HttpRequestPtr req);
    Task<HttpResponsePtr> login(HttpRequestPtr req);

    Task<HttpResponsePtr> logout(HttpRequestPtr req);
    Task<HttpResponsePtr> logoutAll(HttpRequestPtr req);

    Task<HttpResponsePtr> getSessions(HttpRequestPtr req);

    Task<HttpResponsePtr> changePassword(HttpRequestPtr req);
};