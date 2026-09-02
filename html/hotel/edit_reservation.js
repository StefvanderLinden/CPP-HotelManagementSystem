
// reservation_data object with the info

/*
{
  "bookingNumber": 3,
  "comments": "",
  "endDate": "2026-07-26",
  "guestId": 5,
  "hasBreakfast": false,
  "isPaid": false,
  "numberOfGuests": 3,
  "paymentMethod": 3,
  "roomList": [
    101,
    102,
    104
  ],
  "startDate": "2026-07-23",
  "totalPrice": 375
}
*/
currentMode = "EDIT";

console.log(reservation_data);

const form_header_div = document.getElementById("reservation_form_header");
const date_start_input = document.getElementById("inputDateStart");
const date_end_input = document.getElementById("inputDateEnd");
const comments_textarea_input = document.getElementById("commentsTextArea");
const breakfast_checkbox = document.getElementById("breakfastSwitch");
const paid_checkbox = document.getElementById("hasPayedSwitch");
const payment_method_select = document.getElementById("selectPaymentMethod");

form_header_div.innerHTML = "Reservering wijzigen";
date_start_input.value = reservation_data.startDate;
date_end_input.value = reservation_data.endDate;
guest_amount_input.value = reservation_data.numberOfGuests;
comments_textarea_input.value = reservation_data.comments;
breakfast_checkbox.checked = reservation_data.hasBreakfast;
paid_checkbox.checked = reservation_data.isPaid;
payment_method_select.value = getPaymentMethodName(reservation_data.paymentMethod);

function getPaymentMethodName(paymentMethodId) {
    switch (paymentMethodId) {
        case 3: return "debitcard";
        case 1: return "creditcard";
        case 2: return "cash";
        default: return "cash";
    }
}

onDateChange().then(() => {
  // when the rooms are loaded in select the ones that are in the reservation
  document.querySelectorAll('#rooms_table tbody tr').forEach(row => {
    if (reservation_data.roomList.includes(parseInt(row.cells[0].textContent))) {
      row.classList.add(table_selected);
      selected_rows.add(parseInt(row.cells[0].textContent));
      

      updateTotalRoomsSelected(1);
      let room_price = parseFloat(row.cells[7].textContent);
      updateTotalPrice(room_price);
      updateGuestCapacity(parseInt(row.cells[2].textContent));
    }
  });
});

post_url = "/post/hotel/edit_reservation";
bookingNumToAdd = reservation_data.bookingNumber;
guestIdToAdd = reservation_data.guestId;

document.getElementById("guestButton").innerHTML = "";
document.getElementById("existingGuestFields").innerHTML = "";
document.getElementById("inputDateStart").setAttribute("readonly", true);
document.getElementById("inputDateEnd").setAttribute("readonly", true);
document.getElementById("inputDateStart").style.backgroundColor = "#b4b6b7b3";
document.getElementById("inputDateEnd").style.backgroundColor = "#b4b6b7b3";
