 #include "util/EnumToString.h"
 #include <unordered_map>
 #include "model/AuthorizationEnums.h"

    std::string EnumToString::getIDTypeString(IDType idType) {
        static std::unordered_map<IDType, std::string> idTypeMap = 
        {
        {IDType::UNKNOWN, "Onbekend"},
        {IDType::PASSPORT, "Paspoort"},
        {IDType::ID_CARD, "ID-kaart"},
        {IDType::DRIVERS_LICENSE, "Rijbewijs"}
        };
        return idTypeMap[idType];
    }

    std::string EnumToString::getPaymentMethodString(PaymentMethod paymentMethod) {
        static std::unordered_map<PaymentMethod, std::string> paymentMethodMap = 
        {
        {PaymentMethod::UNKNOWN, "Onbekend"},
        {PaymentMethod::CREDIT, "Creditcard"},
        {PaymentMethod::CASH, "Contant"},
        {PaymentMethod::DEBIT, "Pinpas"}
        };
        return paymentMethodMap[paymentMethod];
    }

    std::string EnumToString::getRoomStatusString(RoomStatus roomStatus) {
        static std::unordered_map<RoomStatus, std::string> roomStatusMap = 
        {
        {RoomStatus::UNKNOWN, "Onbekend"},
        {RoomStatus::FREE, "Beschikbaar"},
        {RoomStatus::OCCUPIED, "Bezet"},
        {RoomStatus::MAINTENANCE, "Onderhoud"},
        {RoomStatus::CLEANING, "Schoonmaken"}
        };
        return roomStatusMap[roomStatus];
    }

    std::string EnumToString::getRoomTypeString(RoomType roomType) {
        static std::unordered_map<RoomType, std::string> roomTypeMap = 
        {
        {RoomType::UNKNOWN, "Onbekend"},
        {RoomType::ECONOMY, "Economy"},
        {RoomType::NORMAL, "Standaard"},
        {RoomType::LUXURY, "Luxurieus"}
        };
        return roomTypeMap[roomType];
    }