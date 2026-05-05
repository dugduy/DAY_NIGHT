#pragma once
#include <string>
#include <vector>
#include <drogon/utils/coroutine.h>

class AccountsLinkRoomsRepo
{
public:
    static AccountsLinkRoomsRepo& instance();

    drogon::Task<> insert(const std::string& username,
                          const std::string& room);

    drogon::Task<> remove(const std::string& username,
                          const std::string& room);

    drogon::Task<bool> exists(const std::string& username,
                              const std::string& room);

    drogon::Task<std::vector<std::string>> getRooms(const std::string& username);

    drogon::Task<std::vector<std::string>> getUsers(const std::string& room);

private:
    AccountsLinkRoomsRepo() = default;
};