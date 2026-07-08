#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00  // Windows 8
#endif
#include "httplib.h"
#include "model/hotelroom.h"

int main() {
    httplib::Server svr;

    svr.Get("/hi", [](const httplib::Request &, httplib::Response &res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        
        res.set_content("Hello World!", "text/plain");
        std::cout << "got_request";
    });

    // Handle POST requests to /post
    svr.Post("/post", [](const httplib::Request& req, httplib::Response& res) {
        std::cout << "Received body: " << req.body << std::endl;
         
        // Echo it back as JSON
        std::string response = "{\"received\":\"" + req.body + "\"}";
        res.set_content(response, "application/json");
    });

    svr.set_mount_point("/", "./public");

    svr.listen("0.0.0.0", 8080);
}