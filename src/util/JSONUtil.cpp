#include "util/JSONUtil.h"
#include "json.hpp"
#include <string>
#include <fstream>

using json = nlohmann::json;

json MolvenoUtil::readJSONData(const std::string &filePath) {
    auto inputFile = std::ifstream{filePath};
    auto output = json::parse(inputFile);
    inputFile.close();
    return output;
}

void MolvenoUtil::writeJSONData(const std::string &filePath, const json &JSONData) {
    auto outputFile = std::ofstream{filePath};
    outputFile << std::setw(4) << JSONData << std::endl;
    outputFile.close();
}

json MolvenoUtil::hotelReservationToJSON(const HotelReservation &reservation)
{
    return json{
        {"bookingNumber", reservation.bookingNumber},
        {"numberOfGuests", reservation.numberOfGuests},
        {"isPaid", reservation.isPaid},
        {"hasBreakfast", reservation.hasBreakfast},
        {"totalPrice", reservation.totalPrice},
        {"paymentMethod", reservation.paymentMethod},
        {"startDate", std::format("{:%Y-%m-%d}", reservation.startDate)},
        {"endDate", std::format("{:%Y-%m-%d}", reservation.endDate)},
        {"guestId", reservation.contactGuestID},
        {"roomList", reservation.roomList},
        {"comments", reservation.comments}};
}

json MolvenoUtil::restaurantReservationToJSON(const RestaurantReservation &reservation)
{
    return json{
        {"startDate", std::format("{:%Y-%m-%d}", reservation.date)},
        {"startTime", std::format("{:02}:{:02}", reservation.startTime.hours().count(), reservation.startTime.minutes().count())},
        {"endTime", std::format("{:02}:{:02}", reservation.endTime.hours().count(), reservation.endTime.minutes().count())},
        {"numberOfGuests", reservation.numberOfGuests},
        {"guestName", reservation.name},
        {"diet", reservation.diet},
        {"comments", reservation.comments},
        {"tableList", reservation.tableList}};
}
