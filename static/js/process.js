// Get the input field and search button elements
const input2 = document.getElementById('serial3');
const button2 = document.getElementById('search3');
const enterEditModeButton2 = document.getElementById("enter-edit-mode2");
const exitEditModeButton2 = document.getElementById("exit-edit-mode2");
const saveAndCancelButtonContainer2 = document.getElementById("save-cancel-buttons-container2");
const inputsAndSelects2 = document.querySelectorAll('input[id^="c"]');
const check1 = document.querySelectorAll('input[id^="ca"]');
const check = document.querySelectorAll('input[id^="ca"],input[id^="cb"]');
const process = document.querySelector('#c1');
//const prealarm = document.querySelector('#c2');
//const check2 = document.querySelectorAll('input[id^="cb"]');
const cancelButton2 = document.querySelector("#save-cancel-buttons-container2 button:first-child");
const saveButton2 = document.querySelector("#save-cancel-buttons-container2 button:last-child");

//Search
// Add an input event listener to the input field
button2.setAttribute('disabled', '');
input2.addEventListener('input', function(event) {
    // Check if the value matches the specified pattern
    const isValid = event.target.validity.valid;
  
    // Toggle the invalid feedback and button disabled state
    if (isValid) {
      input2.classList.remove('is-invalid');
      button2.removeAttribute('disabled');
    } else {
      input2.classList.add('is-invalid');
      button2.setAttribute('disabled', '');
    }
});
document.addEventListener('click', function(event) {
    // Check if the target of the event is the input field or any of its descendants
    const isInput = event.target === input2 || input2.contains(event.target);
  
    // If the target is the input field or any of its descendants, do nothing, otherwise, remove the is-invalid class
    if (!isInput) {
      input2.classList.remove('is-invalid');
    }
});
$(".form3").hide();
inputsAndSelects2.forEach(element => {
  element.disabled = true;
});
//////////
let initialValues2 = {};
//enter edit mode
enterEditModeButton2.addEventListener("click", () => {
    // store initial values
    inputsAndSelects2.forEach(element => {
    if (element.type === "checkbox") {
      initialValues2[element.id]=element.checked;
    }else{
      initialValues2[element.id] = element.value;}
    });
    //console.log(initialValues1);
    inputsAndSelects2.forEach(element => {
      element.disabled = false;
    });
    if(process.checked){
      check.forEach(element=>{
        element.disabled = false;
      });
    }
    else{
      check.forEach(element=>{
        element.disabled =true;
      });
    }
    /*check1.forEach(item=>{
      if(item.checked){
        document.getElementById(item.id.replace("ca","cb")).disabled=false;
      }
      else{
        document.getElementById(item.id.replace("ca","cb")).disabled=true;
      }
    });*/

    enterEditModeButton2.classList.add("d-none");
    exitEditModeButton2.classList.remove("d-none");
    saveAndCancelButtonContainer2.classList.remove("d-none");
});
//exit enter mode
exitEditModeButton2.addEventListener("click", () => {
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
        saveChanges2();
      } else if (result.isDenied) {
       // Swal.fire('Changes are not saved', '', 'info')
       declineChanges2();
      }
      inputsAndSelects2.forEach(element => {
        element.disabled = true;
      }); 
      exitEditModeButton2.classList.add("d-none");
      enterEditModeButton2.classList.remove("d-none");
      saveAndCancelButtonContainer2.classList.add("d-none");
    })
    
});

process.addEventListener('change', function() {
  if(this.checked){
    check.forEach(element=>{
      element.disabled = false;
    });
  }
  else{
    check.forEach(element=>{
      element.disabled =true;
    });
  }
});
/*prealarm.addEventListener('change', function() {
  if(prealarm.checked){
    document.getElementById("tc1").classList.remove("d-none");
  }
  else{
    document.getElementById("tc1").classList.add("d-none");
  }
});*/
/*check1.forEach(function(item) {
  item.addEventListener('change', function() {
  if(item.checked){
    document.getElementById(item.id.replace("ca","cb")).disabled=false;
  }
  else{
    document.getElementById(item.id.replace("ca","cb")).disabled=true;
  }
});
});*/
var serial2="";
$("#search3").click(function(){

    $(".form3").hide();
    inputsAndSelects2.forEach(element => {
    element.disabled = true;
    }); 
    exitEditModeButton2.classList.add("d-none");
    enterEditModeButton2.classList.remove("d-none");
    saveAndCancelButtonContainer2.classList.add("d-none");

    $(this).attr("disabled", "disabled");
    var device={serial:$("#serial3").val()};
    //console.log($("#serial2").val());
    $.ajax({
    url: "/sys-advance",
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
        console.log(data);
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
          $(".form3").show();
          populate2(data);
          $("#search3").removeAttr("disabled");
          serial2=$("#serial3").val();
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

    $("#search3").removeAttr("disabled");
});
function populate2(data) {
    if(data.c1 == 1) {
      $("#c1").prop("checked", true);
    } else {
      $("#c1").prop("checked", false);
    }
    if(data.c4 == 1) {
      $("#c4").prop("checked", true);
    } else {
      $("#c4").prop("checked", false);
    }
    if(data.c5 == 1) {
      $("#c5").prop("checked", true);
    } else {
      $("#c5").prop("checked", false);
    }
   /* if(data.c2 == 1) {
      $("#c2").prop("checked", true);
    } else {
      $("#c2").prop("checked", false);
    }
    var c3Value = data.c3;
    $("#c3").val(c3Value);*/
    /*if(prealarm.checked){
      document.getElementById("tc1").classList.remove("d-none");
    }
    else{
      document.getElementById("tc1").classList.add("d-none");
    }*/
    
    if(data.ca.length>0){
      if(data.ca.includes("tamperEvident")){
        $("#ca1").prop("checked", true);
      }else {
        $("#ca1").prop("checked", false);
      }
      if(data.ca.includes("offline")){
        $("#ca2").prop("checked", true);
      }else {
        $("#ca2").prop("checked", false);
      }
      if(data.ca.includes("undervoltage")){
        $("#ca3").prop("checked", true);
      }else {
        $("#ca3").prop("checked", false);
      }
      if(data.ca.includes("trigger")){
        $("#ca4").prop("checked", true);
      }else {
        $("#ca4").prop("checked", false);
      }
      if(data.ca.includes("ipcDisconnection")){
        $("#ca5").prop("checked", true);
      }else {
        $("#ca5").prop("checked", false);
      }
      if(data.ca.includes("batteryLost")){
        $("#ca6").prop("checked", true);
      }else {
        $("#ca6").prop("checked", false);
      }
      if(data.ca.includes("batteryLow")){
        $("#ca7").prop("checked", true);
      }else {
        $("#ca7").prop("checked", false);
      }
      if(data.ca.includes("LANFault")){
        $("#ca8").prop("checked", true);
      }else {
        $("#ca8").prop("checked", false);
      }
      if(data.ca.includes("WiFiFault")){
        $("#ca9").prop("checked", true);
      }else {
        $("#ca9").prop("checked", false);
      }
      if(data.ca.includes("cellularFault")){
        $("#ca10").prop("checked", true);
      }else {
        $("#ca10").prop("checked", false);
      }
      if(data.ca.includes("power")){
        $("#ca11").prop("checked", true);
      }else {
        $("#ca11").prop("checked", false);
      }
      if(data.ca.includes("peripheralPower")){
        $("#ca12").prop("checked", true);
      }else {
        $("#ca12").prop("checked", false);
      }
      if(data.ca.includes("ATSAbnormal")){
        $("#ca13").prop("checked", true);
      }else {
        $("#ca13").prop("checked", false);
      }
      if(data.ca.includes("RFFault")){
        $("#ca14").prop("checked", true);
      }else {
        $("#ca14").prop("checked", false);
      }
    } 
    /*if(data.cb.length>0){
      if(data.cb.includes("tamperEvident")){
        $("#cb1").prop("checked", true);
      }else {
        $("#cb1").prop("checked", false);
      }
      if(data.cb.includes("offline")){
        $("#cb2").prop("checked", true);
      }else {
        $("#cb2").prop("checked", false);
      }
      if(data.cb.includes("undervoltage")){
        $("#cb3").prop("checked", true);
      }else {
        $("#cb3").prop("checked", false);
      }
      if(data.cb.includes("trigger")){
        $("#cb4").prop("checked", true);
      }else {
        $("#cb4").prop("checked", false);
      }
      if(data.cb.includes("ipcDisconnection")){
        $("#cb5").prop("checked", true);
      }else {
        $("#cb5").prop("checked", false);
      }
      if(data.cb.includes("batteryLost")){
        $("#cb6").prop("checked", true);
      }else {
        $("#cb6").prop("checked", false);
      }
      if(data.cb.includes("batteryLow")){
        $("#cb7").prop("checked", true);
      }else {
        $("#cb7").prop("checked", false);
      }
      if(data.cb.includes("LANFault")){
        $("#cb8").prop("checked", true);
      }else {
        $("#cb8").prop("checked", false);
      }
      if(data.cb.includes("WiFiFault")){
        $("#cb9").prop("checked", true);
      }else {
        $("#cb9").prop("checked", false);
      }
      if(data.cb.includes("cellularFault")){
        $("#cb10").prop("checked", true);
      }else {
        $("#cb10").prop("checked", false);
      }
      if(data.cb.includes("power")){
        $("#cb11").prop("checked", true);
      }else {
        $("#cb11").prop("checked", false);
      }
      if(data.cb.includes("peripheralPower")){
        $("#cb12").prop("checked", true);
      }else {
        $("#cb12").prop("checked", false);
      }
      if(data.cb.includes("ATSAbnormal")){
        $("#cb13").prop("checked", true);
      }else {
        $("#cb13").prop("checked", false);
      }
      if(data.cb.includes("RFFault")){
        $("#cb14").prop("checked", true);
      }else {
        $("#cb14").prop("checked", false);
      }
    }*/
    

    

}
///cancel button
cancelButton2.addEventListener("click", () => {
 declineChanges2();
});
//save button
saveButton2.addEventListener("click", () => {
  saveChanges2();
});
function saveChanges2(){
var updateValues2={};
updateValues2["ca"]=[];
updateValues2["cb"]=[];
inputsAndSelects2.forEach(element => {
  if(element.id.startsWith("ca")  ){
    if(element.checked) updateValues2["ca"].push(element.value);
  }
  else if(element.id.startsWith("cb")  ){
    if(element.checked) updateValues2["cb"].push(element.value);
  }else if (element.type === "checkbox") {
     updateValues2[element.id]=element.checked;
  }else{
    updateValues2[element.id] = element.value;}
});
updateValues2["serial"]=serial2;

$.ajax({
    url: "/update-sys-advance",
    type: "POST",
    dataType: "json",
    contentType: "application/json",
    data: JSON.stringify(updateValues2),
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
              // store initial values
              inputsAndSelects2.forEach(element => {
                if (element.type === "checkbox") {
                  initialValues2[element.id]=element.checked;
                }else{
                  initialValues2[element.id] = element.value;}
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
function declineChanges2(){
 // set values to initial values
 inputsAndSelects2.forEach(element => {
  if (element.type === "checkbox") {
    element.checked=initialValues2[element.id];
  }else{
  element.value = initialValues2[element.id];}
});
if(process.checked){
  check.forEach(element=>{
    element.disabled = false;
  });
}
else{
  check.forEach(element=>{
    element.disabled =true;
  });
}
/*check1.forEach(item=>{
  if(item.checked){
    document.getElementById(item.id.replace("ca","cb")).disabled=false;
  }
  else{
    document.getElementById(item.id.replace("ca","cb")).disabled=true;
  }
});
if(prealarm.checked){
      document.getElementById("tc1").classList.remove("d-none");
    }
    else{
      document.getElementById("tc1").classList.add("d-none");
}*/

}