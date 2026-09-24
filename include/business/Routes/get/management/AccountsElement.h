#pragma once
#include "business/routes/IRoute.h"
#include "business/Routes/RouteType.h"
#include "httplib.h"

class AccountsElement : public IRoute
{
public:
    virtual RouteType getRouteType() override;
    virtual std::string getPath() override;
    virtual std::function<void(const httplib::Request &, httplib::Response &)> getHandler() override;
};