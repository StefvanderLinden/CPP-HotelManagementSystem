# Molveno HTTP REST API

## GET (Server → Gebruiker)

| Path | Type | Response body |
|---|---|---|
| `/hotel/reservations` | HTML Page | Page where you can see the current reservations |
| `/hotel/make_reservation` | HTML Page | Page where you can make a new reservation |
| `/hotel/hotelrooms` | HTML Page | Page where you can see the hotel rooms and their status |
| `/financial/financials` | HTML Page | Page with the financial dashboard |
| `/get_element/hotel_reservations_table` | HTML Table | Html `<table>` element that is filled in with data of the current hotel reservations |

## POST (Gebruiker → Server)

| Path | Type | Request body |
|---|---|---|
| `/post/hotel/make_reservation` | JSON object, still have to decide | A reservation that has been submitted from the `/hotel/make_reservation` page |
