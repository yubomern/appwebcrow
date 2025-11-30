// Get the input field and search button elements
const input1 = document.getElementById('serial2');
const button1 = document.getElementById('search2');
const enterEditModeButton1 = document.getElementById("enter-edit-mode1");
const exitEditModeButton1 = document.getElementById("exit-edit-mode1");
const saveAndCancelButtonContainer1 = document.getElementById("save-cancel-buttons-container1");
const inputsAndSelects1 = document.querySelectorAll('input[id^="b"]');
const cancelButton1 = document.querySelector("#save-cancel-buttons-container1 button:first-child");
const saveButton1 = document.querySelector("#save-cancel-buttons-container1 button:last-child");
const list=document.querySelectorAll('#b1,#b2,#b3,#b4, #b6, #b8, #b10');
//Search
// Add an input event listener to the input field
button1.setAttribute('disabled', '');
input1.addEventListener('input', function(event) {
    // Check if the value matches the specified pattern
    const isValid = event.target.validity.valid;
  
    // Toggle the invalid feedback and button disabled state
    if (isValid) {
      input1.classList.remove('is-invalid');
      button1.removeAttribute('disabled');
    } else {
      input1.classList.add('is-invalid');
      button1.setAttribute('disabled', '');
    }
});
document.addEventListener('click', function(event) {
    // Check if the target of the event is the input field or any of its descendants
    const isInput = event.target === input1 || input1.contains(event.target);
  
    // If the target is the input field or any of its descendants, do nothing, otherwise, remove the is-invalid class
    if (!isInput) {
      input1.classList.remove('is-invalid');
    }
});
$(".form2").hide();
inputsAndSelects1.forEach(element => {
  element.disabled = true;
});

//hid show time input
list.forEach(function(item) {
  item.addEventListener('change', function() {
  if(item.checked){
    document.getElementById("t"+item.id).classList.remove("d-none");
  }
  else{
    document.getElementById("t"+item.id).classList.add("d-none");
  }
});
});

//////////
let initialValues1 = {};
//enter edit mode
enterEditModeButton1.addEventListener("click", () => {
    // store initial values
    inputsAndSelects1.forEach(element => {
    if (element.type === "checkbox") {
      initialValues1[element.id]=element.checked;
    }else{
      initialValues1[element.id] = element.value;}
    });
    //console.log(initialValues1);
    inputsAndSelects1.forEach(element => {
      element.disabled = false;
    });
    enterEditModeButton1.classList.add("d-none");
    exitEditModeButton1.classList.remove("d-none");
    saveAndCancelButtonContainer1.classList.remove("d-none");
});
//exit enter mode
exitEditModeButton1.addEventListener("click", () => {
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
        saveChanges1()
      } else if (result.isDenied) {
       // Swal.fire('Changes are not saved', '', 'info')
       declineChanges1();
      }
      inputsAndSelects1.forEach(element => {
        element.disabled = true;
      }); 
      exitEditModeButton1.classList.add("d-none");
      enterEditModeButton1.classList.remove("d-none");
      saveAndCancelButtonContainer1.classList.add("d-none");
    })
    
});


var serial1="";
$("#search2").click(function(){

    $(".form2").hide();
    inputsAndSelects1.forEach(element => {
    element.disabled = true;
    }); 
    exitEditModeButton1.classList.add("d-none");
    enterEditModeButton1.classList.remove("d-none");
    saveAndCancelButtonContainer1.classList.add("d-none");

    $(this).attr("disabled", "disabled");
    var device={serial:$("#serial2").val()};
    //console.log($("#serial2").val());
    $.ajax({
    url: "/sys-faults",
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
          $(".form2").show();
          populate1(data);
          $("#search2").removeAttr("disabled");
          serial1=$("#serial2").val();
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

    $("#search2").removeAttr("disabled");
});
function populate1(data) {
    if(data.b1 == 1) {
      $("#b1").prop("checked", true);
    } else {
      $("#b1").prop("checked", false);
    }
    if(data.b2 == 1) {
      $("#b2").prop("checked", true);
    } else {
      $("#b2").prop("checked", false);
    }
    if(data.b3 == 1) {
      $("#b3").prop("checked", true);
    } else {
      $("#b3").prop("checked", false);
    }
    if(data.b4 == 1) {
      $("#b4").prop("checked", true);
    } else {
      $("#b4").prop("checked", false);
    }
    var b5Value = data.b5;
    $("#b5").val(b5Value);
    if(data.b6 == 1) {
      $("#b6").prop("checked", true);
    } else {
      $("#b6").prop("checked", false);
    }
    var b7Value = data.b7;
    $("#b7").val(b5Value);
    if(data.b8 == 1) {
      $("#b8").prop("checked", true);
    } else {
      $("#b8").prop("checked", false);
    }
    var b9Value = data.b9;
    $("#b9").val(b9Value);
    if(data.b10 == 1) {
      $("#b10").prop("checked", true);
    } else {
      $("#b10").prop("checked", false);
    }
    var b11Value = data.b11;
    $("#b11").val(b11Value);
    $("#b12").val(data.b12);
    $("#b13").val(data.b13);
    $("#b14").val(data.b14);
    list.forEach(item => {
      if(item.checked){
        document.getElementById("t"+item.id).classList.remove("d-none");
      }
      else{
        document.getElementById("t"+item.id).classList.add("d-none");
      }
    });
}
///cancel button
cancelButton1.addEventListener("click", () => {
 declineChanges1();
});
//save button
saveButton1.addEventListener("click", () => {
  saveChanges1();
});
function saveChanges1(){
var updateValues1={};
inputsAndSelects1.forEach(element => {
  if (element.type === "checkbox") {
    updateValues1[element.id]=element.checked;
  }else{
    updateValues1[element.id] = element.value;}
});
updateValues1["serial"]=serial1;
$.ajax({
    url: "/update-sys-faults",
    type: "POST",
    dataType: "json",
    contentType: "ablication/json",
    data: JSON.stringify(updateValues1),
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
function declineChanges1(){
 // set values to initial values
 inputsAndSelects1.forEach(element => {
  if (element.type === "checkbox") {
    element.checked=initialValues1[element.id];
  }else{
  element.value = initialValues1[element.id];}
});
list.forEach(item => {
  if(item.checked){
    document.getElementById("t"+item.id).classList.remove("d-none");
  }
  else{
    document.getElementById("t"+item.id).classList.add("d-none");
  }
});
}