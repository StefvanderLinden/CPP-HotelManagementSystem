#include "util/RoomEnumToString.h"
#include <vector>
#include "model/RoomEnums.h"

std::string RoomEnums::getRoomStatusString(RoomStatus roomStatus)
{
    static std::unordered_map<RoomStatus, std::string> roomStatusMap = 
    {
        {RoomStatus::CLEANING, "Schoonmaken bezig"}, 
        {RoomStatus::FREE, "Vrij"}, 
        {RoomStatus::MAINTENANCE, "Onderhoud"}, 
        {RoomStatus::OCCUPIED, "Bezet"}, 
        {RoomStatus::UNKNOWN, "Onbekend"}
    };

    return roomStatusMap[roomStatus];
}

std::string RoomEnums::getRoomTypeString(RoomType roomType)
{
    static std::unordered_map<RoomType, std::string> roomTypeMap = 
    {
        {RoomType::ECONOMY, "Economy"}, 
        {RoomType::LUXURY, "Luxurious"}, 
        {RoomType::NORMAL, "Standard"}, 
        {RoomType::UNKNOWN, "Unknown"}
    };

    return roomTypeMap[roomType];
}

std::string RoomEnums::getRoomViewString(RoomView roomView)
{
    static std::unordered_map<RoomView, std::string> roomViewMap = 
    {
        {RoomView::LAKE, "Lake"}, 
        {RoomView::MOUNTAIN, "Mountain"}, 
        {RoomView::STANDARD, "Standaard"}, 
        {RoomView::UNKNOWN, "Unknown"}
    };

    return roomViewMap[roomView];
}

std::string RoomEnums::getBedTypeString(BedType bedType)
{
    static std::unordered_map<BedType, std::string> bedTypeMap = 
    {
        {BedType::DOUBLE, "Double"}, 
        {BedType::SINGLE, "Single"}, 
        {BedType::UNKNOWN, "Unknown"}
    };

    return bedTypeMap[bedType];
}
std::string RoomEnums::getBedTypeFromVector(std::vector<BedType> bedList)
{
    std::string result = "";
    int singleAmount = 0;
    int doubleAmount = 0;
    for (auto bedType : bedList) {
        if (bedType == BedType::SINGLE) {
            singleAmount++;
        } else if (bedType == BedType::DOUBLE)
            doubleAmount++;
    }

    if (singleAmount > 0) {
        result += std::to_string(singleAmount) + "Single";
    }

    if (doubleAmount > 0) {
        if (singleAmount > 0) {
            result += ", ";
        }
        result += std::to_string(doubleAmount) + "Double";
    }

    return result;
}