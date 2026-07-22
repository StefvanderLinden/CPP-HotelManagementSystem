#pragma once
#include <string>
#include "GuestEnums.h"

struct Guest {

    long id;

    IDType idType;

    std::string firstName;
    std::string surname;
    std::string mailAddress;
    std::string homeAddress;
    std::string phoneNum;

};