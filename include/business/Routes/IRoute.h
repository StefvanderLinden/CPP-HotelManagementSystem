#pragma once
#include <string>
#include "httplib.h"
#include "RouteType.h"

class IRoute {
    public: 
        virtual ~IRoute() = default;
        virtual RouteType getRouteType() = 0;
        virtual std::string getPath() = 0;
        virtual std::function<void(const httplib::Request &, httplib::Response &)> getHandler() = 0;
    protected:
        IRoute() = default;
        IRoute(const IRoute&) = default;
        IRoute& operator=(const IRoute&) = default;
        IRoute(IRoute&&) = default;
        IRoute& operator=(IRoute&&) = default;
};
