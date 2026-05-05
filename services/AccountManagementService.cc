#include "AccountManagementService.h"
#include "../repositories/AccountsLinkRoomsRepo.h"
#include "../repositories/AccountRepo.h"

using namespace drogon;

AccountManagementService& AccountManagementService::instance() {
    static AccountManagementService inst;
    return inst;
}

// --- PROFILE ---

Task<std::optional<AccountDTO>> AccountManagementService::getAccountProfile(const std::string& username) {
    if (username.empty()) co_return std::nullopt;
    
    auto entity = co_await AccountRepo::instance().getAccount(username);
    if (!entity) co_return std::nullopt;
    
    co_return AccountDTO{
        std::move(entity->username), 
        std::move(entity->nickname), 
        std::move(entity->avatarUrl), 
        std::move(entity->bio)
    };
}

Task<void> AccountManagementService::updateAccountProfile(const AccountDTO& dto) {
    if (dto.username.empty()) co_return;
    
    co_await AccountRepo::instance().upsertProfile({
        dto.username, 
        dto.nickname, 
        dto.avatarUrl, 
        dto.bio
    });
}

// --- MEMBERSHIP ---

Task<void> AccountManagementService::addUserToRoom(const std::string& username, const std::string& room) {
    if (username.empty() || room.empty()) co_return;
    co_await AccountsLinkRoomsRepo::instance().insert(username, room);
}

Task<void> AccountManagementService::removeUserFromRoom(const std::string& username, const std::string& room) {
    if (username.empty() || room.empty()) co_return;
    co_await AccountsLinkRoomsRepo::instance().remove(username, room);
}

Task<bool> AccountManagementService::isUserInRoom(const std::string& username, const std::string& room) {
    if (username.empty() || room.empty()) co_return false;
    co_return co_await AccountsLinkRoomsRepo::instance().exists(username, room);
}

Task<std::vector<std::string>> AccountManagementService::getRoomsOfUser(const std::string& username) {
    if (username.empty()) co_return {};
    co_return co_await AccountsLinkRoomsRepo::instance().getRooms(username);
}

Task<std::vector<std::string>> AccountManagementService::getUsersInRoom(const std::string& room) {
    if (room.empty()) co_return {};
    co_return co_await AccountsLinkRoomsRepo::instance().getUsers(room);
}