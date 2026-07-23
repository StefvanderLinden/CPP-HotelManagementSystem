#pragma once

#include <string>
#include "model/GuestEnums.h"
#include "model/RoomEnums.h"

namespace EnumToString {
    
    std::string getIDTypeString(IDType idType);

    std::string getPaymentMethodString(PaymentMethod paymentMethod);

    std::string getRoomTypeString(RoomType roomType);
}