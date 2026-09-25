/*
  javascript file that will be appended to make_reservation.html when the user edits a guest
*/

currentMode = "EDIT";

const form_header_div = document.getElementById("guest_form_header");

form_header_div.innerHTML = "Gast wijzigen";
inputFirstName.value = guest_data.first_name;
inputLastName.value = guest_data.last_name;
inputEmail.value = guest_data.email;
inputPhoneNumber.value = guest_data.phone_number;
inputAddress.value = guest_data.adress;
document.getElementById("selectIdType").value = getIdType(guest_data.id_type);

function getIdType(idType) {
    switch (idType) {
        case 1: return "Paspoort";
        case 2: return "ID Kaart";
        case 3: return "Rijbewijs";
        default: return "Paspoort";
    }
}

post_url = "/post/guests/edit_guest";
guestIdToAdd = guest_data.guestID;