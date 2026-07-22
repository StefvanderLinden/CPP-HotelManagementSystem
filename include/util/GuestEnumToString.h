#pragma once

#include <string>
#include "model/GuestEnums.h"

namespace GuestEnums {
    
    std::string getIDTypeString(IDType idType);

    std::string getPaymentMethodString(PaymentMethod paymentMethod);
}