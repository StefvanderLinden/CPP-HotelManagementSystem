#include <map>
#include <string>

#include "model/GuestEnums.h"

PaymentMethod GuestEnums::getPaymentMethod(std::string method)
{
    static std::map<std::string, PaymentMethod> paymentMethodMap = {
        {"cash", PaymentMethod::CASH},
        {"creditcard", PaymentMethod::CREDIT},
        {"debitcard", PaymentMethod::DEBIT}
    };

    return paymentMethodMap[method];
}

IDType GuestEnums::getIDType(std::string idType) {
    static std::map<std::string, IDType> IDTypeMap {
        {"ID Kaart", IDType::ID_CARD}, 
        {"Paspoort", IDType::PASSPORT},
        {"Rijbewijs", IDType::DRIVERS_LICENSE}
    };

    return IDTypeMap[idType];
}