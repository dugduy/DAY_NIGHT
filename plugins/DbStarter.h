#pragma once

#include <drogon/plugins/Plugin.h>

class DbStarter : public drogon::Plugin<DbStarter>
{
public:
    void initAndStart(const Json::Value &config) override;
    void shutdown() override;
};