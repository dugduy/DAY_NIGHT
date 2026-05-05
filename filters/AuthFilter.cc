#include "AuthFilter.h"
#include <drogon/drogon.h>
#include <drogon/HttpResponse.h>
#include "../plugins/AuthService.h"

using namespace drogon;

void AuthFilter::doFilter(const HttpRequestPtr& req,
                         FilterCallback&& fcb,
                         FilterChainCallback&& fccb)
{
    // lấy token từ cookie
    const auto& token = req->getCookie("token");

    if (token.empty())
    {
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k401Unauthorized);
        fcb(resp);
        return;
    }

    auto authService = app().getPlugin<AuthService>();

    // 🚀 coroutine workaround
    async_run([req, token,
               fcb = std::move(fcb),
               fccb = std::move(fccb),
               authService]() mutable -> Task<void>
    {
        auto usernameOpt = co_await authService->getUserByToken(token);

        if (!usernameOpt.has_value())
        {
            auto resp = HttpResponse::newHttpResponse();
            resp->setStatusCode(k401Unauthorized);
            fcb(resp);
            co_return;
        }

        // attach username
        req->attributes()->insert("username", usernameOpt.value());

        // pass tiếp
        fccb();
    });
}