/*
  javascript file that will be appended to make_reservation.html when the user edits a reservation
*/

currentMode = "EDIT";

const form_header_div = document.getElementById("form_header");
const date_input = document.getElementById("inputDateStart");
const start_time_input = document.getElementById("inputTimeStart");
const duration_input = document.getElementById("inputDuration");
const guest_num_input = document.getElementById("inputGuestNum");
const name_input = document.getElementById("inputName");
const diet_input = document.getElementById("inputDiet");
const comments_textarea_input = document.getElementById("inputComment");

form_header_div.innerHTML = "Reservering wijzigen";
date_input.value = reservation_data.startDate;
start_time_input.value = reservation_data.startTime;
duration_input.value = reservation_data.duration;
guest_num_input.value = reservation_data.numberOfGuests;
diet_input.value = reservation_data.diet;
comments_textarea_input.value = reservation_data.comments;

// Check if current URL has a booking number parameter
const currentUrlParams = new URLSearchParams(window.location.search);
bookingNumToAdd = currentUrlParams.get('bookingNumber');

onTimeChange().then(() => {
  // when the tables are loaded in select the ones that are in the reservation
  document.querySelectorAll('tr').forEach(row => {
    if (reservation_data.tableList.includes(parseInt(row.cells[0].textContent.split(' ')[1]))) {
      row.setAttribute('data-selected', 'true');
      row.classList.add("table-primary");
      selectedTables.add(parseInt(row.cells[0].textContent.split(' ')[1]));
      console.log('selectedTables:', selectedTables);
    }
  });
  updatePreview();
});

// select guest
if(reservation_data.isHotelGuest){
  hotelGuestSwitch.checked = true;
  toggleHotelGuest();
  selectHotelGuest.value = reservation_data.guestName;
} else{
  name_input.value = reservation_data.guestName;
}



post_url = "/post/restaurant/edit_reservation";
bookingNumToAdd = reservation_data.bookingNumber;

date_input.setAttribute("readonly", true);
date_input.style.backgroundColor = "#b4b6b7b3";
