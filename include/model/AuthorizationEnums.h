#pragma once
#include "json.hpp"

enum class AuthorizationType {
    HOTEL_RESERVATION_EDIT, 
    HOTEL_RESERVATION_DELETE, 
    HOTEL_ROOMS_EDIT, 
    HOTEL_ROOMS_DELETE, 
    VIEW_LOG, 
    RESTAURANT_RESERVATION_EDIT, 
    RESTAURANT_RESERVATION_DELETE, 
    GUESTS_EDIT, 
    GUESTS_DELETE, 
    EDIT_PASSWORD,
};

NLOHMANN_JSON_SERIALIZE_ENUM(AuthorizationType, {
    {AuthorizationType::HOTEL_RESERVATION_EDIT, "hotel_reservation_edit"},
    {AuthorizationType::HOTEL_RESERVATION_DELETE, "hotel_reservation_delete"},
    {AuthorizationType::HOTEL_ROOMS_EDIT, "hotel_rooms_edit"},
    {AuthorizationType::HOTEL_ROOMS_DELETE, "hotel_rooms_delete"},
    {AuthorizationType::VIEW_LOG, "view_log"},
    {AuthorizationType::RESTAURANT_RESERVATION_EDIT, "restaurant_reservation_edit"},
    {AuthorizationType::RESTAURANT_RESERVATION_DELETE, "restaurant_reservation_delete"},
    {AuthorizationType::GUESTS_EDIT, "guests_edit"},
    {AuthorizationType::GUESTS_DELETE, "guests_delete"},
    {AuthorizationType::EDIT_PASSWORD, "edit_password"}
})