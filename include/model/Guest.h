#include <string>
#include "GuestEnums.h"

struct Guest {

    long ID;

    IDType idType;

    std::string FirstName;
    std::string Surname;
    std::string MailAddress;
    std::string HomeAddress;
    std::string PhoneNum;

};