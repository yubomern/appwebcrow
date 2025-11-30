// Get the input field and search button elements
const input = document.getElementById('serial1');
const button = document.getElementById('search1');
const buttonSave = document.getElementById('saveBtn');
const inputs = document.querySelectorAll('input[id="ip"], input[id="mask"],input[id="gate"],input[id="dns1"],input[id="dns2"]');
var isValidInput = new Array(inputs.length).fill(true);
// Add an input event listener to the input field
button.setAttribute('disabled', '');
input.addEventListener('input', function(event) {
  // Check if the value matches the specified pattern
  const isValid = event.target.validity.valid;

  // Toggle the invalid feedback and button disabled state
  if (isValid) {
    input.classList.remove('is-invalid');
    button.removeAttribute('disabled');
  } else {
    input.classList.add('is-invalid');
    button.setAttribute('disabled', '');
  }
});
function updateSaveButton() {
    // Check if all inputs are valid
    const allInputsValid = isValidInput.every(valid => valid);
    // Toggle the button disabled state
    if (allInputsValid) {
      buttonSave.removeAttribute('disabled');
    } else {
      buttonSave.setAttribute('disabled', '');
    }
}

inputs.forEach(function(item, index) {
item.addEventListener('input', function(event) {
    // Check if the value matches the specified pattern
    isValidInput[index] = event.target.validity.valid;
    // Toggle the invalid feedback
    if (isValidInput[index]) {
    item.classList.remove('is-invalid');
    } else {
    item.classList.add('is-invalid');
    }
    // Update the Save button state
    updateSaveButton();
});
});
// Add a click event listener to the document object
document.addEventListener('click', function(event) {
    // Check if the target of the event is the input field or any of its descendants
    const isInput = event.target === input || input.contains(event.target);
  
    // If the target is the input field or any of its descendants, do nothing, otherwise, remove the is-invalid class
    if (!isInput) {
      input.classList.remove('is-invalid');
    }
});
var serial="";
$("#search1").click(function(){
    $("#datatablesSimple").DataTable().clear().draw();
    $(this).attr("disabled", "disabled");
    var device={serial:$("#serial1").val()};
    console.log($("#serial1").val());
    $.ajax({
    url: "/network-interfaces",
    type: "POST",
    dataType: "json",
    data: JSON.stringify(device),
    beforeSend: function() {
        swal.fire({
            html:'' ,
            showConfirmButton: false,
            allowOutsideClick: false,
            allowEscapeKey: false,
            didOpen: () => {
                Swal.showLoading();
                
            }
        });
    },
    success: function(response) {Swal.close();
    // Handle success response from server
    if (!response) {Swal.close();
        console.error("Error: Response is empty.");
        return;
    }
    try {

        var data=response;
        //console.log(data);
        //console.log(datatablesSimple);
        if(response.status==0){
            Swal.fire({
            title: 'Appareil introuvable!',
            //text: 'Do you want to continue',
            icon: 'error',
            confirmButtonText: 'Ok'
            })
        }
        else if(response.status==1){
            Swal.fire({
            title: 'Appareil hors ligne!',
    text: "L'appareil n'est pas connecté au serveur d'application principal",
            //text: 'Do you want to continue',
            icon: 'error',
            confirmButtonText: 'Ok'
            })
        }
        else {
            populateDataTable(response);
            $("#search1").removeAttr("disabled");
            serial=$("#serial1").val();
        }
        
    } catch (e) {
        // Handle the case where the response body contains invalid JSON data
        console.error("Error parsing JSON response:", e);
    }
    },
    error: function(xhr, status, error) {Swal.close();
        // Handle error response from server
        if(xhr.status === 400){
            Swal.fire({
            title: 'Bad Request!',
            //text: 'Do you want to continue',
            icon: 'error',
            confirmButtonText: 'Ok'
            })
        //alert("Bad Request: Please check the input parameters.");
    } else if(xhr.status === 500){
        Swal.fire({
            title: 'Internal Server Error!',
            //text: 'Do you want to continue',
            icon: 'error',
            confirmButtonText: 'Ok'
            })
        //alert("Internal Server Error: Please try again later.");
    } else {
        alert("Error: " + error);
    }
    }
    });

    $("#search1").removeAttr("disabled");
});
function populateDataTable(data) {
    $("#datatablesSimple").DataTable().clear().draw();
    $('#datatablesSimple').DataTable({
        "language": language,
        paging: false,
        ordering: false,
        info: false,
        searching: false,
        scrollX: true,
        destroy: true
      });
    var row = 1;
   
    $.each(data, function (index, value) {
        
    $('#datatablesSimple').dataTable().fnAddData( [
        //row,
        value.id,
        value.id==1?"Câblé":"WI-FI",
        value.type,
        value.ip,
        value.mask,
        value.gate,
        value.dns1,
        value.dns2,
        value.mac,
        value.http,
        "<a class='edit' title='Modifier' data-toggle='tooltip'><i class='material-icons'>&#xE254;</i></a> <a class='update' title='Update' data-toggle='tooltip'><i class='material-icons'>update</i></a>"

        ]);

    row++;
    });
}
// Edit row on edit button click
var tab;
$(document).on("click", ".edit", function(){
isValidInput = new Array(inputs.length).fill(true);
inputs.forEach(function(item) {
    item.classList.remove('is-invalid');
});
buttonSave.removeAttribute('disabled');
tab=$(this);
document.getElementById('id').value = $(this).parents("tr").find('td:nth-child(1)').text();
if($(this).parents("tr").find('td:nth-child(3)').text()=="static")
document.getElementById('type').value = 2;
else if($(this).parents("tr").find('td:nth-child(3)').text()=="dynamic")
document.getElementById('type').value = 1;
document.getElementById('ip').value =$(this).parents("tr").find('td:nth-child(4)').text();
document.getElementById('mask').value = $(this).parents("tr").find('td:nth-child(5)').text();
document.getElementById('gate').value = $(this).parents("tr").find('td:nth-child(6)').text();  
document.getElementById('dns1').value = $(this).parents("tr").find('td:nth-child(7)').text();
document.getElementById('dns2').value = $(this).parents("tr").find('td:nth-child(8)').text();


openModal();
});
function openModal() {
document.getElementById("backdrop").style.display = "block"
document.getElementById("exampleModal").style.display = "block"
document.getElementById("exampleModal").classList.add("show");
const selectElement = document.getElementById('type');
const ipInput = document.getElementById('ip');
const maskInput = document.getElementById('mask');
const gatewayInput = document.getElementById('gate');
const dns1Input = document.getElementById('dns1');
const dns2Input = document.getElementById('dns2');
if(selectElement.value==1){
ipInput.disabled = true;
maskInput.disabled = true;
gatewayInput.disabled = true;
dns1Input.disabled = true;
dns2Input.disabled = true;

}
else {
ipInput.disabled = false;
maskInput.disabled = false;
gatewayInput.disabled = false;
dns1Input.disabled = false;
dns2Input.disabled = false;
}
selectElement.addEventListener('click', function() {
if (this.value === '1') {
ipInput.disabled = true;
maskInput.disabled = true;
gatewayInput.disabled = true;
dns1Input.disabled = true;
dns2Input.disabled = true;
inputs.forEach(function(item) {
    item.classList.remove('is-invalid');
});
buttonSave.removeAttribute('disabled');
} else {
ipInput.disabled = false;
maskInput.disabled = false;
gatewayInput.disabled = false;
dns1Input.disabled = false;
dns2Input.disabled = false;
updateSaveButton();
}
});
const closeButton = document.querySelector('#exampleModal .btn-close');
const modal = new bootstrap.Modal(document.querySelector('#exampleModal'));

closeButton.addEventListener('click', function() {
closeModal();
});

}
function closeModal() {
document.getElementById("backdrop").style.display = "none"
document.getElementById("exampleModal").style.display = "none"
document.getElementById("exampleModal").classList.remove("show");
}
function saveInfo() {
const id= document.getElementById('id').value;
const type = document.getElementById('type').value;
const ip= document.getElementById('ip').value;
const mask = document.getElementById('mask').value;
const gate = document.getElementById('gate').value;
const dns1 = document.getElementById('dns1').value;
const dns2= document.getElementById('dns2').value;
var net={
serial:serial,
id:id,
ip:ip,
mask:mask,
gate:gate,
dns1:dns1,
dns2:dns2
}
if(type==1) net['type']="dynamic";
else if(type==2) net['type']="static";
$.ajax({
url: "/update-network",
type: "POST",
dataType: "json",
contentType: "application/json",
data: JSON.stringify(net),
beforeSend: function() {
    swal.fire({
        html:'' ,
        showConfirmButton: false,
        allowOutsideClick: false,
        allowEscapeKey: false,
        didOpen: () => {
            Swal.showLoading();
            
        }
    });
},
success: function(response) {Swal.close();
// Handle success response from server
if (!response) {
console.error("Error: Response is empty.");
return;
}
try {
    if(response.output==0){
        Swal.fire({
        title: 'Appareil introuvable!',
        //text: 'Do you want to continue',
        icon: 'error',
        confirmButtonText: 'Ok'
      })
      }
      else if(response.output==1){
          Swal.fire({
          title: 'Appareil hors ligne!',
    text: "L'appareil n'est pas connecté au serveur d'application principal",
          //text: 'Do you want to continue',
          icon: 'error',
          confirmButtonText: 'Ok'
          })
      }
      else if(response.output==2){
          Swal.fire({
          icon: 'success',
          confirmButtonText: 'Ok'
          })
tab.parents("tr").find('td:nth-child(3)').text(net['type']);
tab.parents("tr").find('td:nth-child(4)').text(net['ip']);
tab.parents("tr").find('td:nth-child(5)').text(net['mask']);
tab.parents("tr").find('td:nth-child(6)').text(net['gate']);
tab.parents("tr").find('td:nth-child(7)').text(net['dns1']);
tab.parents("tr").find('td:nth-child(8)').text(net['dns2']);
        }
} catch (e) {
// Handle the case where the response body contains invalid JSON data
console.error("Error parsing JSON response:", e);
}
},
error: function(xhr, status, error) {Swal.close();
// Handle error response from server
if(xhr.status === 400){
Swal.fire({
title: 'Bad Request!',
//text: 'Do you want to continue',
icon: 'error',
confirmButtonText: 'Ok'
})
//alert("Bad Request: Please check the input parameters.");
} else if(xhr.status === 500){
Swal.fire({
title: xhr.responseText,
//text: 'Do you want to continue',
icon: 'error',
confirmButtonText: 'Ok'
})
//alert("Internal Server Error: Please try again later.");
} else {
alert("Error: " + error);
}
},
complete: function () {
    // Close the modal here (assuming closeModal1 is a function to close the modal)
    closeModal();
}
});

}
/* const saveBtn = document.getElementById("saveBtn");

saveBtn.addEventListener('click', function() {
saveInfo();
});*/
$("#saveBtn").click(function(){
saveInfo();
});
$("#cancelBtn").click(function(){
closeModal();
});


  
