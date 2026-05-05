#pragma once
#include <string>
#include <vector>
#include <optional>
#include <drogon/utils/coroutine.h>

struct AccountDTO {
    std::string username;
    std::string nickname;
    std::string avatarUrl;
    std::string bio;
};

class AccountManagementService {
public:
    static AccountManagementService& instance();

    // Profile
    drogon::Task<std::optional<AccountDTO>> getAccountProfile(const std::string& username);
    drogon::Task<void> updateAccountProfile(const AccountDTO& dto);

    // Membership
    drogon::Task<void> addUserToRoom(const std::string& username, const std::string& room);
    drogon::Task<void> removeUserFromRoom(const std::string& username, const std::string& room);
    drogon::Task<bool> isUserInRoom(const std::string& username, const std::string& room);
    drogon::Task<std::vector<std::string>> getRoomsOfUser(const std::string& username);
    drogon::Task<std::vector<std::string>> getUsersInRoom(const std::string& room);

private:
    AccountManagementService() = default;
};