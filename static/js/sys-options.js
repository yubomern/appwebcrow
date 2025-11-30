// Get the input field and search button elements
const input = document.getElementById('serial1');
const button = document.getElementById('search1');
const enterEditModeButton = document.getElementById("enter-edit-mode");
const exitEditModeButton = document.getElementById("exit-edit-mode");
const saveAndCancelButtonContainer = document.getElementById("save-cancel-buttons-container");
const inputsAndSelects = document.querySelectorAll('input[id^="p"], select[id^="p"]');
const cancelButton = document.querySelector("#save-cancel-buttons-container button:first-child");
const saveButton = document.querySelector("#save-cancel-buttons-container button:last-child");
let initialValues = {};
// Add an input event listener to the input field
button.setAttribute('disabled', '');
input.addEventListener('input', function(event) {
  // Check ifyyythe value matches the specified pattern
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
document.addEventListener('click', function(event) {
  // Check if the target of the event is the input field or any of its descendants
  const isInput = event.target === input || input.contains(event.target);

  // If the target is the input field or any of its descendants, do nothing, otherwise, remove the is-invalid class
  if (!isInput) {
    input.classList.remove('is-invalid');
  }
});
const events = ['mousemove', 'touchmove']
$(".form1").hide();

inputsAndSelects.forEach(element => {
  element.disabled = true;
});
//enter edit mode
enterEditModeButton.addEventListener("click", () => {
  // store initial values
  inputsAndSelects.forEach(element => {
  if (element.type === "checkbox") {
    initialValues[element.id]=element.checked;
  }else{
    initialValues[element.id] = element.value;}
  });
  //console.log(initialValues);
  inputsAndSelects.forEach(element => {
    element.disabled = false;
  });
  enterEditModeButton.classList.add("d-none");
  exitEditModeButton.classList.remove("d-none");
  saveAndCancelButtonContainer.classList.remove("d-none");
});
//exit enter mode
exitEditModeButton.addEventListener("click", () => {
  Swal.fire({
    showDenyButton: true,
    focusConfirm: false,
    allowOutsideClick: false,
    confirmButtonText:
      '<i class="fa fa-thumbs-up"></i> Enregistrer',
    denyButtonText:
      '<i class="fa-solid fa-ban"></i> Annuler'
  }).then((result) => {
    if (result.isConfirmed) {
      saveChanges()
    } else if (result.isDenied) {
     // Swal.fire('Changes are not saved', '', 'info')
     declineChanges();
    }
    inputsAndSelects.forEach(element => {
      element.disabled = true;
    }); 
    exitEditModeButton.classList.add("d-none");
    enterEditModeButton.classList.remove("d-none");
    saveAndCancelButtonContainer.classList.add("d-none");
  })
  
});
$.each(events, function(k,v) {
  $('#volume').on(v, function() {
    $('#timetext').text($('#volume').val());
  });
})
var serial="";
$("#search1").click(function(){
  /**** */
    $(".form1").hide();
    inputsAndSelects.forEach(element => {
    element.disabled = true;
    }); 
    exitEditModeButton.classList.add("d-none");
    enterEditModeButton.classList.remove("d-none");
    saveAndCancelButtonContainer.classList.add("d-none");
   /***** */
    $(this).attr("disabled", "disabled");
    var device={serial:$("#serial1").val()};
    //console.log($("#serial1").val());
    $.ajax({
    url: "/sys-options",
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
    if (!response) {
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
          $(".form1").show();
          populate(data);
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
function populate(data) {
    /*if(data.p1 == 1) {
      $("#p1").prop("checked", true);
    } else {
      $("#p1").prop("checked", false);
    }*/
    if(data.p2 == 1) {
      $("#p2").prop("checked", true);
    } else {
      $("#p2").prop("checked", false);
    }
    if(data.p4 == 1) {
      $("#p4").prop("checked", true);
    } else {
      $("#p4").prop("checked", false);
    }
    /*if(data.p5 == 1) {
      $("#p5").prop("checked", true);
    } else {
      $("#p5").prop("checked", false);
    }
    if(data.p6 == 1) {
      $("#p6").prop("checked", true);
    } else {
      $("#p6").prop("checked", false);
    }*/
    if(data.p7 == 1) {
      $("#p7").prop("checked", true);
    } else {
      $("#p7").prop("checked", false);
    }
    if(data.p8 == 1) {
      $("#p8").prop("checked", true);
    } else {
      $("#p8").prop("checked", false);
    }
    if(data.p9 == 1) {
      $("#p9").prop("checked", true);
    } else {
      $("#p9").prop("checked", false);
    }
    /*if(data.p10 == 1) {
      $("#p10").prop("checked", true);
    } else {
      $("#p10").prop("checked", false);
    }*/
    if(data.p11 == 1) {
      $("#p11").prop("checked", true);
    } else {
      $("#p11").prop("checked", false);
    }
    if(data.p12 == 1) {
      $("#p12").prop("checked", true);
    } else {
      $("#p12").prop("checked", false);
    }
    if(data.p13 == 1) {
      $("#p13").prop("checked", true);
    } else {
      $("#p13").prop("checked", false);
    }
    if(data.p15 == 1) {
      $("#p15").prop("checked", true);
    } else {
      $("#p15").prop("checked", false);
    }
    if(data.p17 == 1) {
      $("#p17").prop("checked", true);
    } else {
      $("#p17").prop("checked", false);
    }
    if(data.p18 == 1) {
      $("#p18").prop("checked", true);
    } else {
      $("#p18").prop("checked", false);
    }
    if(data.p20 == 1) {
      $("#p20").prop("checked", true);
    } else {
      $("#p20").prop("checked", false);
    }
    if(data.p21 == 1) {
      $("#p21").prop("checked", true);
    } else {
      $("#p21").prop("checked", false);
    }
    if(data.p22 == 1) {
      $("#p22").prop("checked", true);
    } else {
      $("#p22").prop("checked", false);
    }
    $('#p3').val(data.p3);
    $('#timetext').text(data.p3);
    var p14Value = data.p14;
    $("#p14").val(p14Value);
    var p16Value = data.p16;
    $('#p16').val(p16Value);
    $('#p161').val(data.p161);
    var p19Value = data.p19;
    $("#p19").val(p19Value);
}
$('#p3').on('change', function() {
$('#timetext').text($(this).val());
});
///cance button
cancelButton.addEventListener("click", () => {
 declineChanges();
});
//save button
saveButton.addEventListener("click", () => {
  saveChanges();
});
function saveChanges(){
var updateValues={};
inputsAndSelects.forEach(element => {
  if (element.type === "checkbox") {
    updateValues[element.id]=element.checked;
  }else{
    updateValues[element.id] = element.value;}
});
updateValues["serial"]=serial;
$.ajax({
    url: "/update-sys-options",
    type: "POST",
    dataType: "json",
    contentType: "application/json",
    data: JSON.stringify(updateValues),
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
        // Try to parse the response as JSON
        var data = JSON.parse(JSON.stringify(response));
        //console.log(data);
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
              //title: 'Good Job!',
              //text: 'Do you want to continue',
              icon: 'success',
              confirmButtonText: 'Ok'
              })
            // restore initial values
            inputsAndSelects.forEach(element => {
              if (element.type === "checkbox") {
                initialValues[element.id]=element.checked;
              }else{
                initialValues[element.id] = element.value;}
              });

        }
        else{
           
          Swal.fire({
            title: response.resp,
            //text: 'Do you want to continue',
            icon: 'error',
            confirmButtonText: 'Ok'
            })
            
        }
            
        // Handle the parsed JSON data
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
            title:  xhr.responseText,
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
}
function declineChanges(){
 // set values to initial values
 inputsAndSelects.forEach(element => {
  if (element.type === "checkbox") {
    element.checked=initialValues[element.id];
  }else{
  element.value = initialValues[element.id];}
});
$('#timetext').text(initialValues["p3"]);
}