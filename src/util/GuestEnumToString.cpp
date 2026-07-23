 #include "util/GuestEnumToString.h"
 #include <unordered_map>

    
    std::string GuestEnums::getIDTypeString(IDType idType) {
        static std::unordered_map<IDType, std::string> idTypeMap = 
        {
        {IDType::UNKNOWN, "Onbekend"},
        {IDType::PASSPORT, "Paspoort"},
        {IDType::ID_CARD, "ID-kaart"},
        {IDType::DRIVERS_LICENSE, "Rijbewijs"}
        };
        return idTypeMap[idType];
    }

    std::string GuestEnums::getPaymentMethodString(PaymentMethod paymentMethod) {
        static std::unordered_map<PaymentMethod, std::string> paymentMethodMap = 
        {
        {PaymentMethod::UNKNOWN, "Onbekend"},
        {PaymentMethod::CREDIT, "Creditcard"},
        {PaymentMethod::CASH, "Contant"},
        {PaymentMethod::DEBIT, "Pinpas"}
        };
        return paymentMethodMap[paymentMethod];
    }