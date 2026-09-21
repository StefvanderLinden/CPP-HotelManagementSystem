#pragma once
#include "json.hpp"

enum class AuthorizationType {EDIT_PRICES, EDIT_RESERVATIONS, EDIT_GUESTS};

NLOHMANN_JSON_SERIALIZE_ENUM(AuthorizationType, {
    {AuthorizationType::EDIT_PRICES, "edit_prices"}, 
    {AuthorizationType::EDIT_RESERVATIONS, "edit_reservations"}, 
    {AuthorizationType::EDIT_GUESTS, "edit_guests"}
})