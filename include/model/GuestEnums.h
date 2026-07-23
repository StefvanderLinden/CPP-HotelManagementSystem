#pragma once

enum class IDType {UNKNOWN, PASSPORT, ID_CARD, DRIVERS_LICENSE};
enum class PaymentMethod {UNKNOWN, CREDIT, CASH, DEBIT};

namespace GuestEnums {
    PaymentMethod getPaymentMethod(std::string method);

    IDType getIDType(std::string idType);
}
