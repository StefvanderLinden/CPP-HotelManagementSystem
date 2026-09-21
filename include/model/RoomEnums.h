#pragma once
#include "json.hpp"

enum class RoomStatus {UNKNOWN, FREE, OCCUPIED, MAINTENANCE, CLEANING};
enum class RoomType {UNKNOWN, ECONOMY, NORMAL, LUXURY};
enum class RoomView {UNKNOWN, STANDARD, MOUNTAIN, LAKE};
enum class BedType {UNKNOWN, SINGLE, DOUBLE};


NLOHMANN_JSON_SERIALIZE_ENUM(RoomStatus, {
    {RoomStatus::FREE, "free"}, 
    {RoomStatus::OCCUPIED, "occupied"}, 
    {RoomStatus::MAINTENANCE, "maintenance"}, 
    {RoomStatus::CLEANING, "cleaning"}
}) 

NLOHMANN_JSON_SERIALIZE_ENUM(RoomType, {
    {RoomType::ECONOMY, "economy"}, 
    {RoomType::NORMAL, "standard"}, 
    {RoomType::LUXURY, "luxurious"}, 
})

NLOHMANN_JSON_SERIALIZE_ENUM(RoomView, {
    {RoomView::STANDARD, "standard"}, 
    {RoomView::MOUNTAIN, "mountain"}, 
    {RoomView::LAKE, "lake"} 
})

NLOHMANN_JSON_SERIALIZE_ENUM(BedType, {
    {BedType::SINGLE, "single"}, 
    {BedType::DOUBLE, "double"}, 
})
