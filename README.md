# C++ Hotel Management System
This is an application made to serve as a central system for a Hotel with a Restaurant

## Background
In our Software Engineering course we had a few simulated client cases.
This case was for a client that had a Hotel with Restaurant and wanted to move from an old paper system to a digital one to prevent mistakes such as double bookings

## Tech Stack
This project was made with C++ for the backend server with [CMake](https://cmake.org/) as it's build system and HTML/JavaScript for the web frontend, it also uses the [BootStrap](https://getbootstrap.com/) web framework for its UI

Used C++ Libraries: 
1. [httplib](https://github.com/yhirose/cpp-httplib) for the web server
2. [nlohmann json](https://github.com/nlohmann/json) for JSON serialization and deserialization
3. [inja](https://github.com/pantor/inja) for HTML Templates

## Architecture
The system needed to be able to have multiple users working on it so we chose to make a web application because it is relatively easy to install and access compared to standalone applications, install on one pc / server and access it on any device through a web browser with a URL.
That also forced us to store our data on a central device/server so we could have multiple users working with the same data and resolve race conditions without much complexity

We used httplib for the HTTP server because it was easy to setup and required little boilerplate which was important for us at the time since our team had varied experience with HTTP.
Looking back we could have better went for a different framework like [crow](https://github.com/crowcpp/crow) or [drogon](https://github.com/drogonframework/drogon) because they already have JSON, Routing and Templating Support built in whereas we had to find solutions for that ourselves since [httplib](https://github.com/yhirose/cpp-httplib) did not


## How to Install
1. prerequisites: CMake, Windows(We haven't tested on mac/linux)
2. clone the repository with git
4. build the executable: 
   ```
   cmake -S . -B build
   cmake --build build
   ```
5. navigate to the build directory:
   ```
   cd build/
   ```
7. run the executable:
   ```
   ./MolvenoResort.exe
   ```
8. navigate to the url printed in the console (most likely: http://localhost:8080/home)

## Features
* Make, Edit and Delete Hotel Reservations
* Make, Edit and Delete Restaurant Reservations
* See a restaurant overview of the current day
* Make, Edit and Delete Guests
* Audits are gated behind passwords
* Each employee has their own account with unique password
* Authorised employees/managers can create new accounts
* Audits are logged
  

