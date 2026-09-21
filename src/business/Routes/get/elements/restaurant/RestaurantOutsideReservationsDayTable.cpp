#include "business/Routes/get/elements/restaurant/RestaurantOutsideReservationsDayTable.h"
#include "data/JSONRestaurantReservationRepository.h"
#include "inja.hpp"
#include "util/FormatUtil.h"

RouteType RestaurantOutsideReservationsDayTable::getRouteType()
{
    return RouteType::GET;
}

std::string RestaurantOutsideReservationsDayTable::getPath()
{
    return "/restaurant/dashboard/outside_tables";
}

std::function<void(const httplib::Request &, httplib::Response &)> RestaurantOutsideReservationsDayTable::getHandler()
{
    return [&](const httplib::Request &req, httplib::Response &res)
    {
        // Http request handling

        inja::Environment env;
        nlohmann::json data;

        data["rows"] = {};

        // get date from path parameters
        if (req.has_param("selected_date"))
        {
            auto selected_date = MolvenoUtil::stringToYearMonthDay(req.get_param_value("selected_date"));

            auto reservations = JSONRestaurantReservationRepository{}.findAll();

            // remove all reservations are that outside
            std::erase_if(reservations, [selected_date](const auto &item)
                          { 
                            if (item.second.tableList.empty()) return true;
                            return item.second.date != selected_date || item.second.tableList.at(0) < 29; });

            for (const auto &[key, reservation] : reservations)
            {
                nlohmann::json res;
                res["id"] = reservation.id;
                res["text"] = 
                    "Tafel: " +
                    std::to_string(reservation.tableList.at(0)) +
                    " (" +
                    MolvenoUtil::hh_mm_ssToString(reservation.startTime) +
                    " - " +
                    MolvenoUtil::hh_mm_ssToString(reservation.endTime) +
                    ") " +
                    reservation.name +
                    "<br>" +
                    std::to_string(reservation.numberOfGuests) + " Gasten";

                    data["rows"].push_back(res);
            }
        }

        std::string html = R"(
                <thead>
                    <tr>
                        <th class="sticky-top bg-light small">Terras:</th>
                    </tr>
                </thead>
                <tbody>
                    {% if rows %}
                        {% for row in rows %}
                            <tr data-id="{{ row.id }}">
                                <td>{{ row.text }}</td>
                            </tr>
                        {% endfor %}
                    {% endif %}
                </tbody>
            )";

        res.set_content(env.render(html, data), "text/html");
    };
}
