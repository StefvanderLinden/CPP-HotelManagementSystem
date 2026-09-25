#include "util/JSONUtil.h"
#include "json.hpp"
#include <string>
#include <fstream>
#include "util/FormatUtil.h"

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
    double timeDifference = MolvenoUtil::timeDifferenceInHours(reservation.startTime, reservation.endTime);
    std::string duration = (timeDifference == std::floor(timeDifference) ?  std::format("{:.0f}", timeDifference) : std::format("{:.1f}", timeDifference)) + " uur";
    return json{
        {"startDate", std::format("{:%Y-%m-%d}", reservation.date)},
        {"startTime", MolvenoUtil::hh_mm_ssToString(reservation.startTime)},
        {"duration", duration},
        {"numberOfGuests", reservation.numberOfGuests},
        {"guestName", reservation.name},
        {"diet", reservation.diet},
        {"comments", reservation.comments},
        {"tableList", reservation.tableList}};
}

json MolvenoUtil::guestToJSON(const Guest &guest) {
    return json{
        {"guestID", guest.id},
        {"id_type", guest.idType},
        {"first_name", guest.firstName},
        {"last_name", guest.surname},
        {"email", guest.mailAddress},
        {"adress", guest.homeAddress},
        {"phone_number", guest.phoneNum}
    };
}