#pragma once
#include "business/routes/IRoute.h"

class DeleteAccountPost : public IRoute {
public:
    virtual RouteType getRouteType() override;
    virtual std::string getPath() override;
    virtual std::function<void(const httplib::Request &, httplib::Response &)> getHandler() override;
};