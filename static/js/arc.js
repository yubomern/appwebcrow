////
//switch arc1 arc2
$(".toggle-btn").click(function () {
    const targetID = $(this).data('target');
    const isExpanded = $(this).attr('aria-expanded') === 'true';
    //$('.toggle-btn').addClass('btn btn-light');
    $('.toggle-btn').removeClass('btn-primary');
    $('.toggle-btn').addClass('btn-outline-secondary');
    // add 'btn-secondary' class to the clicked button
    $(this).addClass('btn-primary');
    $(this).removeClass('btn-outline-secondary');
    if (!isExpanded) {
      $('.collapse').not(`#${targetID}`).collapse('hide');
      $(`#${targetID}`).collapse('show');
    }
    // remove 'btn-primary' class from all buttons
    console.log(targetID);
});
  
// Get the input field and search button elements
const input2 = document.getElementById('serial3');
const button2 = document.getElementById('search3');
button2.setAttribute('disabled', '');
// Add an input event listener to the input field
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
// Add a click event listener to the document object
document.addEventListener('click', function(event) {
    // Check if the target of the event is the input field or any of its descendants
    const isInput = event.target === input2 || input2.contains(event.target);
  
    // If the target is the input field or any of its descendants, do nothing, otherwise, remove the is-invalid class
    if (!isInput) {
      input2.classList.remove('is-invalid');
    }
});
/***EDIT EXIT MODE** */
//ARC1
const enterEditModeButton1a = document.getElementById("enter-edit-mode1a");
const exitEditModeButton1a = document.getElementById("exit-edit-mode1a");
const saveAndCancelButtonContainer1a = document.getElementById("save-cancel-buttons-container1a");
const arcInputsAndSelects = document.querySelectorAll('input[id^="arca"], select[id^="arca"]');
const alarmElements = document.querySelectorAll('li[id^="larca"]:not(#larca1):not(#larca2):not(#larca3):not(#larca5):not(#larca6)');
const cancelButton1a = document.querySelector("#save-cancel-buttons-container1a button:first-child");
const saveButton1a = document.querySelector("#save-cancel-buttons-container1a button:last-child");
let arcInitialValues = {};
//EHOM1
const enterEditModeButton2a = document.getElementById("enter-edit-mode2a");
const exitEditModeButton2a = document.getElementById("exit-edit-mode2a");
const saveAndCancelButtonContainer2a = document.getElementById("save-cancel-buttons-container2a");
const ehomeInputsAndSelects = document.querySelectorAll('input[id^="ehomea"], select[id^="ehomea"]');
const cancelButton2a = document.querySelector("#save-cancel-buttons-container2a button:first-child");
const saveButton2a = document.querySelector("#save-cancel-buttons-container2a button:last-child");
let ehomeInitialValues = {};
//ARC2
//EHOME2
//ARC2
const enterEditModeButton1b = document.getElementById("enter-edit-mode1b");
const exitEditModeButton1b = document.getElementById("exit-edit-mode1b");
const saveAndCancelButtonContainer1b = document.getElementById("save-cancel-buttons-container1b");
const arcInputsAndSelects1 = document.querySelectorAll('input[id^="arcb"], select[id^="arcb"]');
const alarmElements1 = document.querySelectorAll('li[id^="larcb"]:not(#larcb1):not(#larcb2):not(#larcb3):not(#larcb5):not(#larcb6)');
const cancelButton1b = document.querySelector("#save-cancel-buttons-container1b button:first-child");
const saveButton1b = document.querySelector("#save-cancel-buttons-container1b button:last-child");
let arcInitialValues1 = {};
//EHOM2
const enterEditModeButton2b = document.getElementById("enter-edit-mode2b");
const exitEditModeButton2b = document.getElementById("exit-edit-mode2b");
const saveAndCancelButtonContainer2b = document.getElementById("save-cancel-buttons-container2b");
const ehomeInputsAndSelects1 = document.querySelectorAll('input[id^="ehomeb"], select[id^="ehomeb"]');
const cancelButton2b = document.querySelector("#save-cancel-buttons-container2b button:first-child");
const saveButton2b = document.querySelector("#save-cancel-buttons-container2b button:last-child");
let ehomeInitialValues1 = {};

/************* */
/************* */
//ARC1
//enter edit mode
var protocol=document.getElementById("arca3");
enterEditModeButton1a.addEventListener("click", () => {
    // store initial values
    arcInputsAndSelects.forEach(element => {
    if (element.type === "checkbox") {
      arcInitialValues[element.id]=element.checked;
    }else{
        arcInitialValues[element.id] = element.value;}
    });
    //console.log(initialValues1);

    arcInputsAndSelects.forEach(element => {
        element.disabled = false;
    });
    if(protocol.value=="EHome"){
      //enterEditModeButton2a.disabled=false;
      document.getElementById("arca5").disabled=true;
      document.getElementById("arca6").disabled=true;
    }
    else{
      /*exitEditModeButton2a.classList.add("d-none");
      enterEditModeButton2a.classList.remove("d-none");
      saveAndCancelButtonContainer2a.classList.add("d-none");
      enterEditModeButton2a.disabled=true;*/
      document.getElementById("arca5").disabled=false;
      document.getElementById("arca6").disabled=false;
    }
    enterEditModeButton1a.classList.add("d-none");
    exitEditModeButton1a.classList.remove("d-none");
    saveAndCancelButtonContainer1a.classList.remove("d-none");
});
//exit enter mode
exitEditModeButton1a.addEventListener("click", () => {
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
        saveButton1a.click();
      } else if (result.isDenied) {
       // Swal.fire('Changes are not saved', '', 'info')
       arcDeclineChanges();
      }
       
      arcInputsAndSelects.forEach(element => {
      element.disabled = true;
      
      });
      exitEditModeButton1a.classList.add("d-none");
      enterEditModeButton1a.classList.remove("d-none");
      saveAndCancelButtonContainer1a.classList.add("d-none");
    })
    
});
//EHOME
//enter edit mode
enterEditModeButton2a.addEventListener("click", () => {
    // store initial values
    ehomeInputsAndSelects.forEach(element => {
    if (element.type === "checkbox") {
      ehomeInitialValues[element.id]=element.checked;
    }else{
      ehomeInitialValues[element.id] = element.value;}
    });
    //console.log(initialValues1);
    ehomeInputsAndSelects.forEach(element => {
      element.disabled = false;
    });
    enterEditModeButton2a.classList.add("d-none");
    exitEditModeButton2a.classList.remove("d-none");
    saveAndCancelButtonContainer2a.classList.remove("d-none");
});
//exit enter mode
exitEditModeButton2a.addEventListener("click", () => {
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
        saveButton2a.click();
      } else if (result.isDenied) {
       // Swal.fire('Changes are not saved', '', 'info')
       ehomeDeclineChanges();
      }
      ehomeInputsAndSelects.forEach(element => {
        element.disabled = true;
      });
      exitEditModeButton2a.classList.add("d-none");
      enterEditModeButton2a.classList.remove("d-none");
      saveAndCancelButtonContainer2a.classList.add("d-none");
    })
    
});
//for isup

protocol.addEventListener('change', function(event) {
  exitEditModeButton2a.classList.add("d-none");
  enterEditModeButton2a.classList.remove("d-none");
  saveAndCancelButtonContainer2a.classList.add("d-none");
  ehomeDeclineChanges();
  ehomeInputsAndSelects.forEach(element => {
    element.disabled = true;
  });
  if(protocol.value=="EHome"){
    enterEditModeButton2a.disabled=false;
    document.getElementById("arca5").disabled=true;
    document.getElementById("arca6").disabled=true;
    alarmElements.forEach(element => {
      element.classList.add("d-none");
    });
  }
  else{
    
    enterEditModeButton2a.disabled=true;
    document.getElementById("arca5").disabled=false;
    document.getElementById("arca6").disabled=false;
    alarmElements.forEach(element => {
      element.classList.remove("d-none");
    });
  }
});
  /****************** */
//ARC1
function arcDeclineChanges(){
    // set values to initial values
    arcInputsAndSelects.forEach(element => {
     if (element.type === "checkbox") {
       element.checked=arcInitialValues[element.id];
     }else{
     element.value = arcInitialValues[element.id];
    }
   });
  if(protocol.value=="EHome"){
  enterEditModeButton2a.disabled=false;
  document.getElementById("arca5").disabled=true;
  document.getElementById("arca6").disabled=true;
  alarmElements.forEach(element => {
    element.classList.add("d-none");
  });
  }
  else{
    exitEditModeButton2a.classList.add("d-none");
    enterEditModeButton2a.classList.remove("d-none");
    saveAndCancelButtonContainer2a.classList.add("d-none");
    enterEditModeButton2a.disabled=true;
    document.getElementById("arca5").disabled=false;
    document.getElementById("arca6").disabled=false;
    alarmElements.forEach(element => {
      element.classList.remove("d-none");
    });
  }
  if(document.getElementById('arca1').checked){
    if(protocol.value=="EHome") enterEditModeButton2a.disabled=false;
    arcInputsAndSelects.forEach(element => {
      if(element.id=="arca5" || element.id=="arca6"){
        if(protocol.value=="EHome"){
          document.getElementById("arca5").disabled=true;
          document.getElementById("arca6").disabled=true;
        }
        else{
          document.getElementById("arca5").disabled=false;
          document.getElementById("arca6").disabled=false;
        }
      }
      else element.disabled = false;;
  });
  }
  else{
    enterEditModeButton2a.disabled=true;
    arcInputsAndSelects.forEach(element => {
      if(element.id!="arca1")
        element.disabled = true;
    });
    exitEditModeButton2a.classList.add("d-none");
    enterEditModeButton2a.classList.remove("d-none");
    saveAndCancelButtonContainer2a.classList.add("d-none");
    ehomeInputsAndSelects.forEach(element => {
      element.disabled = true;
    });
    
  }
}
function ehomeDeclineChanges(){
 // set values to initial values
 ehomeInputsAndSelects.forEach(element => {
  if (element.type === "checkbox") {
    element.checked=ehomeInitialValues[element.id];
  }else{
  element.value = ehomeInitialValues[element.id];}
});

}
cancelButton1a.addEventListener("click", () => {
    arcDeclineChanges();
});
//save button
//ARC1
saveButton1a.addEventListener("click", () => {
    //arcSaveChanges();
    var arc={}
    arc["arc"]={};
    arc["arc"]["id"]=1;
    arc["arc"]["enabled"]=document.getElementById('arca1').checked;
    arc["arc"]["spare"]=document.getElementById('arca2').checked;
    arc["arc"]["type"]=document.getElementById('arca4').value;

    if(arc["arc"]["type"]=="ipAddress"){

      arc["arc"]["ip"]=document.getElementById('arca5').value;
      arc["arc"]["hostname"]="";
    }
    else{
      arc["arc"]["ip"]="";
      arc["arc"]["hostname"]=document.getElementById('arca5').value;
    }
    
    arc["arc"]["port"]=document.getElementById('arca6').value;
    arc["arc"]["center"]=document.getElementById('arca7').value;
    arc["arc"]["protocol"]=document.getElementById('arca3').value;
    arc["arc"]["mode"]=document.getElementById('arca8').value;
    arc["arc"]["timeout"]=document.getElementById('arca9').value;
    arc["arc"]["retry"]=document.getElementById('arca10').value;
    arc["arc"]["test"]=document.getElementById('arca11').checked;
    arc["arc"]["time"]=document.getElementById('arca12').value;
    arc["arc"]["company"]=document.getElementById('arca13').value;
    arc["arc"]["pircam"]=document.getElementById('arca14').value;
    arc["arc"]["gmt"]=document.getElementById('arca15').checked;
    arc["arc"]["alarm"]=document.getElementById('arca16').checked;
    saveInfo1(arc);

  });
cancelButton2a.addEventListener("click", () => {
    ehomeDeclineChanges();
});
//enblade checkbox
$("#arca1").on('change', function() {
  if(document.getElementById('arca1').checked){
    if(protocol.value=="EHome") enterEditModeButton2a.disabled=false;
    arcInputsAndSelects.forEach(element => {
      if(element.id=="arca5" || element.id=="arca6"){
        if(protocol.value=="EHome"){
          document.getElementById("arca5").disabled=true;
          document.getElementById("arca6").disabled=true;
        }
        else{
          document.getElementById("arca5").disabled=false;
          document.getElementById("arca6").disabled=false;
        }
      }
      else element.disabled = false;;
  });
  }
  else{
    enterEditModeButton2a.disabled=true;
    arcInputsAndSelects.forEach(element => {
      if(element.id!="arca1")
        element.disabled = true;
    });
    exitEditModeButton2a.classList.add("d-none");
    enterEditModeButton2a.classList.remove("d-none");
    saveAndCancelButtonContainer2a.classList.add("d-none");
    ehomeInputsAndSelects.forEach(element => {
      element.disabled = true;
    });
    
  }
});

//save button
//EHOME1
saveButton2a.addEventListener("click", () => {
    var ehome={}
    ehome["ehome"]={};
    ehome["ehome"]["id"]=1;
    ehome["ehome"]["enabled"]=document.getElementById('arca1').checked;
    ehome["ehome"]["type"]=document.getElementById('ehomea1').value;
    if(ehome["ehome"]["type"]=="hostname"){
      ehome["ehome"]["ip"]="";
      ehome["ehome"]["hostname"]=document.getElementById('ehomea2').value;
    }
    else{
      ehome["ehome"]["hostname"]="";
      ehome["ehome"]["ip"]=document.getElementById('ehomea2').value;
    }
    ehome["ehome"]["port"]=document.getElementById('ehomea3').value;
    ehome["ehome"]["dev"]=document.getElementById('ehomea4').value;
    ehome["ehome"]["key"]=document.getElementById('ehomea5').value;
    ehome["ehome"]["network"]=document.getElementById('ehomea7').value;
    ehome["ehome"]["test"]=document.getElementById('ehomea8').checked;
    ehome["ehome"]["time"]=document.getElementById('ehomea9').value;
    saveInfo1(ehome);
  });
function arcSaveChanges(){
}
function ehomeSaveChanges(){
}
$(".form1").hide();
var serial2="";
$("#search3").click(function(){
  /**** */
    $(".form1").hide();
    arcInputsAndSelects.forEach(element => {
      element.disabled = true;
    });
    ehomeInputsAndSelects.forEach(element => {
      element.disabled = true;
    });
    arcInputsAndSelects1.forEach(element => {
      element.disabled = true;
    });
    ehomeInputsAndSelects1.forEach(element => {
      element.disabled = true;
    });
    exitEditModeButton1a.classList.add("d-none");
    enterEditModeButton1a.classList.remove("d-none");
    saveAndCancelButtonContainer1a.classList.add("d-none"); 
    exitEditModeButton2a.classList.add("d-none");
    enterEditModeButton2a.classList.remove("d-none");
    saveAndCancelButtonContainer2a.classList.add("d-none");
    ////
    exitEditModeButton1b.classList.add("d-none");
    enterEditModeButton1b.classList.remove("d-none");
    saveAndCancelButtonContainer1b.classList.add("d-none"); 
    exitEditModeButton2b.classList.add("d-none");
    enterEditModeButton2b.classList.remove("d-none");
    saveAndCancelButtonContainer2b.classList.add("d-none");
   /***** */
    $(this).attr("disabled", "disabled");
    var device={serial:$("#serial3").val()};
    //console.log($("#serial1").val());
    $.ajax({
    url: "/sys-arc",
    type: "POST",
    dataType: "json",
    data: JSON.stringify(device),
    beforeSend: function() {
      swal.fire({
          html:'' ,
          showConfirmButton: false,
          allowOutsideClick: false,
          timerProgressBar: true,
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
          populate1(data);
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
function populate(data) {
  if(data.arc[0].id==1 && data.ehome[0].id==1){
    var arc=data.arc[0];
    var ehome=data.ehome[0];
    if(arc.enabled == 1) {
      $("#arca1").prop("checked", true);
    } else {
      $("#arca1").prop("checked", false);
    }
    if(arc.spare == 1) {
      $("#arca2").prop("checked", true);
    } else {
      $("#arca2").prop("checked", false);
    }
    if(["*ADM-CID","ADM-CID","*SIA-DCS","SIA-DCS","EHome"].includes(arc.protocol)){
      $('#arca3').val(arc.protocol);
    }
    else{
      $('#arca3').val("else");
    }
    if(arc.type=="ipAddress"){
      $('#arca4').val("ipAddress");
      $('#arca5').val(arc.ip);
    }
    else{
      $('#arca4').val("hostName");
      $('#arca5').val(arc.hostname);
    }
    $('#arca6').val(arc.port);
    $('#arca7').val(arc.center);
    $('#arca8').val(arc.mode);
   
    $('#arca9').val(arc.timeout);
    $('#arca10').val(arc.retry);
    if(arc.test == 1) {
      $("#arca11").prop("checked", true);
    } else {
      $("#arca11").prop("checked", false);
    }
    $('#arca12').val(arc.time);
    $('#arca13').val(arc.company);
    $('#arca14').val(arc.pircamp);
    if(arc.gmt == 1) {
      $("#arca15").prop("checked", true);
    } else {
      $("#arca15").prop("checked", false);
    }
    if(arc.alarm == 1) {
      $("#arca16").prop("checked", true);
    } else {
      $("#arca16").prop("checked", false);
    }
    /*********** */
    if(ehome.type=="ipaddress"){
      $('#ehomea1').val("ipaddress");
      $('#ehomea2').val(ehome.ip);
    }
    else{
      $('#ehomea1').val("hostname");
      $('#ehomea2').val(ehome.hostname);
    }
    $('#ehomea3').val(ehome.port);
    $('#ehomea4').val(ehome.dev);
    $('#ehomea5').val(ehome.key);
    if(ehome.registerStatus==1){
      $('#status-badge').addClass('bg-success').text('Online');
    }
    else{
      $('#status-badge').addClass('bg-danger').text('Offline');
    }
    $('#ehomea7').val(ehome.network);
    if(ehome.test == 1) {
      $("#ehomea8").prop("checked", true);
    } else {
      $("#ehomea8").prop("checked", false);
    }
    $("#ehomea9").val(ehome.time);
    if(protocol.value=="EHome"){
      enterEditModeButton2a.disabled=false;
      alarmElements.forEach(element => {
        element.classList.add("d-none");
      });

    }
    else{
      alarmElements.forEach(element => {
        element.classList.remove("d-none");
    });
      exitEditModeButton2a.classList.add("d-none");
      enterEditModeButton2a.classList.remove("d-none");
      saveAndCancelButtonContainer2a.classList.add("d-none");
      enterEditModeButton2a.disabled=true;

    }
  }

}
/****************************************** */
/***EDIT EXIT MODE** */

//ARC2
//enter edit mode
var protocol1=document.getElementById("arcb3");
enterEditModeButton1b.addEventListener("click", () => {
  // store initial values
  arcInputsAndSelects1.forEach(element => {
  if (element.type === "checkbox") {
    arcInitialValues1[element.id]=element.checked;
  }else{
      arcInitialValues1[element.id] = element.value;}
  });
  //console.log(initialValues1);
  arcInputsAndSelects1.forEach(element => {
    element.disabled = false;
  });
  if(protocol1.value=="EHome"){
    //enterEditModeButton2b.disabled=false;
    document.getElementById("arcb5").disabled=true;
    document.getElementById("arcb6").disabled=true;
  }
  else{
   /* exitEditModeButton2b.classList.add("d-none");
    enterEditModeButton2b.classList.remove("d-none");
    saveAndCancelButtonContainer2b.classList.add("d-none");
    enterEditModeButton2b.disabled=true;*/
    document.getElementById("arcb5").disabled=false;
    document.getElementById("arcb6").disabled=false;
  }
  
  enterEditModeButton1b.classList.add("d-none");
  exitEditModeButton1b.classList.remove("d-none");
  saveAndCancelButtonContainer1b.classList.remove("d-none");
});
//exit enter mode
exitEditModeButton1b.addEventListener("click", () => {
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
      saveButton1b.click();
    } else if (result.isDenied) {
     // Swal.fire('Changes are not saved', '', 'info')
     arcDeclineChanges1();
    }
     
    arcInputsAndSelects1.forEach(element => {
      element.disabled = true;
    });
   
    exitEditModeButton1b.classList.add("d-none");
    enterEditModeButton1b.classList.remove("d-none");
    saveAndCancelButtonContainer1b.classList.add("d-none");
  })
  
});
//enblade checkbox
$("#arcb1").on('change', function() {
  if(document.getElementById('arcb1').checked){
    if(protocol1.value=="EHome") enterEditModeButton2b.disabled=false;
    arcInputsAndSelects1.forEach(element => {
      if(element.id=="arcb5" || element.id=="arcb6"){
        if(protocol1.value=="EHome"){
          document.getElementById("arcb5").disabled=true;
          document.getElementById("arcb6").disabled=true;
        }
        else{
          document.getElementById("arcb5").disabled=false;
          document.getElementById("arcb6").disabled=false;
        }
      }
      else element.disabled = false;;
  });
  }
  else{
    enterEditModeButton2b.disabled=true;
    arcInputsAndSelects1.forEach(element => {
      if(element.id!="arcb1")
        element.disabled = true;
    });
    exitEditModeButton2b.classList.add("d-none");
    enterEditModeButton2b.classList.remove("d-none");
    saveAndCancelButtonContainer2b.classList.add("d-none");
    ehomeInputsAndSelects1.forEach(element => {
      element.disabled = true;
    });
  }
});
//EHOME
//enter edit mode
enterEditModeButton2b.addEventListener("click", () => {
  // store initial values
  ehomeInputsAndSelects1.forEach(element => {
  if (element.type === "checkbox") {
    ehomeInitialValues1[element.id]=element.checked;
  }else{
    ehomeInitialValues1[element.id] = element.value;}
  });
  //console.log(initialValues1);
  ehomeInputsAndSelects1.forEach(element => {
    element.disabled = false;
  });
  if(protocol1.value=="EHome"){
    enterEditModeButton2b.disabled=false;
    document.getElementById("arcb5").disabled=true;
    document.getElementById("arcb6").disabled=true;
    
  }
  else{
    exitEditModeButton2b.classList.add("d-none");
    enterEditModeButton2b.classList.remove("d-none");
    saveAndCancelButtonContainer2b.classList.add("d-none");
    enterEditModeButton2b.disabled=true;
    document.getElementById("arcb5").disabled=false;
    document.getElementById("arcb6").disabled=false;
  }
  enterEditModeButton2b.classList.add("d-none");
  exitEditModeButton2b.classList.remove("d-none");
  saveAndCancelButtonContainer2b.classList.remove("d-none");
});
//exit enter mode
exitEditModeButton2b.addEventListener("click", () => {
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
      saveButton2b.click();
    } else if (result.isDenied) {
     // Swal.fire('Changes are not saved', '', 'info')
     ehomeDeclineChanges1();
    }
    ehomeInputsAndSelects1.forEach(element => {
      element.disabled = true;
    });
    exitEditModeButton2b.classList.add("d-none");
    enterEditModeButton2b.classList.remove("d-none");
    saveAndCancelButtonContainer2b.classList.add("d-none");
  })
  
});
//for isup
protocol1.addEventListener('change', function(event) {
  exitEditModeButton2b.classList.add("d-none");
  enterEditModeButton2b.classList.remove("d-none");
  saveAndCancelButtonContainer2b.classList.add("d-none");
  ehomeDeclineChanges1();
  ehomeInputsAndSelects1.forEach(element => {
    element.disabled = true;
  });
  if(protocol1.value=="EHome"){
    enterEditModeButton2b.disabled=false;
    document.getElementById("arcb5").disabled=true;
    document.getElementById("arcb6").disabled=true;
    alarmElements1.forEach(element => {
      element.classList.add("d-none");
    });
  }
  else{
    alarmElements1.forEach(element => {
      element.classList.remove("d-none");
    });
    enterEditModeButton2b.disabled=true;
    document.getElementById("arcb5").disabled=false;
    document.getElementById("arcb6").disabled=false;
  }
});
/****************** */
//ARC1
function arcDeclineChanges1(){
  // set values to initial values
  arcInputsAndSelects1.forEach(element => {
   if (element.type === "checkbox") {
     element.checked=arcInitialValues1[element.id];
   }else{
   element.value = arcInitialValues1[element.id];}
 });
 if(protocol1.value=="EHome"){
  enterEditModeButton2b.disabled=false;
  document.getElementById("arcb5").disabled=true;
  document.getElementById("arcb6").disabled=true;
  alarmElements1.forEach(element => {
    element.classList.add("d-none");
  });
}
else{
  exitEditModeButton2b.classList.add("d-none");
  enterEditModeButton2b.classList.remove("d-none");
  saveAndCancelButtonContainer2b.classList.add("d-none");
  enterEditModeButton2b.disabled=true;
  document.getElementById("arcb5").disabled=false;
  document.getElementById("arcb6").disabled=false;
  alarmElements1.forEach(element => {
    element.classList.remove("d-none");
  });
}
if(document.getElementById('arcb1').checked){
  if(protocol1.value=="EHome") enterEditModeButton2b.disabled=false;
  arcInputsAndSelects1.forEach(element => {
    if(element.id=="arcb5" || element.id=="arcb6"){
      if(protocol1.value=="EHome"){
        document.getElementById("arcb5").disabled=true;
        document.getElementById("arcb6").disabled=true;
      }
      else{
        document.getElementById("arcb5").disabled=false;
        document.getElementById("arcb6").disabled=false;
      }
    }
    else element.disabled = false;;
});
}
else{
  enterEditModeButton2b.disabled=true;
  arcInputsAndSelects1.forEach(element => {
    if(element.id!="arcb1")
      element.disabled = true;
  });
  exitEditModeButton2b.classList.add("d-none");
  enterEditModeButton2b.classList.remove("d-none");
  saveAndCancelButtonContainer2b.classList.add("d-none");
  ehomeInputsAndSelects1.forEach(element => {
    element.disabled = true;
  });
}
}
function ehomeDeclineChanges1(){
// set values to initial values
ehomeInputsAndSelects1.forEach(element => {
if (element.type === "checkbox") {
  element.checked=ehomeInitialValues1[element.id];
}else{
element.value = ehomeInitialValues1[element.id];}
});

}
cancelButton1b.addEventListener("click", () => {
  arcDeclineChanges1();
});
//save button
//ARC2
saveButton1b.addEventListener("click", () => {
  //arcSaveChanges1();
  var arc={}
    arc["arc"]={};
    arc["arc"]["id"]=2;
    arc["arc"]["enabled"]=document.getElementById('arcb1').checked;
    arc["arc"]["spare"]=document.getElementById('arcb2').checked;
    arc["arc"]["type"]=document.getElementById('arcb4').value;

    if(arc["arc"]["type"]=="ipAddress"){

      arc["arc"]["ip"]=document.getElementById('arcb5').value;
      arc["arc"]["hostname"]="";
    }
    else{
      arc["arc"]["ip"]="";
      arc["arc"]["hostname"]=document.getElementById('arcb5').value;
    }
    
    arc["arc"]["port"]=document.getElementById('arcb6').value;
    arc["arc"]["center"]=document.getElementById('arcb7').value;
    arc["arc"]["protocol"]=document.getElementById('arcb3').value;
    arc["arc"]["mode"]=document.getElementById('arcb8').value;
    arc["arc"]["timeout"]=document.getElementById('arcb9').value;
    arc["arc"]["retry"]=document.getElementById('arcb10').value;
    arc["arc"]["test"]=document.getElementById('arcb11').checked;
    arc["arc"]["time"]=document.getElementById('arcb12').value;
    arc["arc"]["company"]=document.getElementById('arcb13').value;
    arc["arc"]["pircam"]=document.getElementById('arcb14').value;
    arc["arc"]["gmt"]=document.getElementById('arcb15').checked;
    arc["arc"]["alarm"]=document.getElementById('arcb16').checked;
    saveInfo1(arc);
});
cancelButton2b.addEventListener("click", () => {
  ehomeDeclineChanges1();
  });
//save button
//EHOM2
saveButton2b.addEventListener("click", () => {
  var ehome={}
    ehome["ehome"]={};
    ehome["ehome"]["id"]=2;
    ehome["ehome"]["enabled"]=document.getElementById('arcb1').checked;
    ehome["ehome"]["type"]=document.getElementById('ehomea1').value;
    if(ehome["ehome"]["type"]=="hostname"){
      ehome["ehome"]["ip"]="";
      ehome["ehome"]["hostname"]=document.getElementById('ehomeb2').value;
    }
    else{
      ehome["ehome"]["hostname"]="";
      ehome["ehome"]["ip"]=document.getElementById('ehomeb2').value;
    }
    ehome["ehome"]["port"]=document.getElementById('ehomeb3').value;
    ehome["ehome"]["dev"]=document.getElementById('ehomeb4').value;
    ehome["ehome"]["key"]=document.getElementById('ehomeb5').value;
    ehome["ehome"]["network"]=document.getElementById('ehomeb7').value;
    ehome["ehome"]["test"]=document.getElementById('ehomeb8').checked;
    ehome["ehome"]["time"]=document.getElementById('ehomeb9').value;
    saveInfo1(ehome);
});
function arcSaveChanges1(){
}
function ehomeSaveChanges1(){
}

function populate1(data) {
if(data.arc[1].id==2 && data.ehome[1].id==2){
  var arc=data.arc[1];
  var ehome=data.ehome[1];
  if(arc.enabled == 1) {
    $("#arcb1").prop("checked", true);
  } else {
    $("#arcb1").prop("checked", false);
  }
  if(arc.spare == 1) {
    $("#arcb2").prop("checked", true);
  } else {
    $("#arcb2").prop("checked", false);
  }
  if(["*ADM-CID","ADM-CID","*SIA-DCS","SIA-DCS","EHome"].includes(arc.protocol)){
    $('#arcb3').val(arc.protocol);
  }
  else{
    $('#arcb3').val("else");
  }
  if(arc.type=="ipAddress"){
    $('#arcb4').val("ipAddress");
    $('#arcb5').val(arc.ip);
  }
  else{
    $('#arcb4').val("hostName");
    $('#arcb5').val(arc.hostname);
  }
  $('#arcb6').val(arc.port);
  $('#arcb7').val(arc.center);
  $('#arcb8').val(arc.mode);
  $('#arcb9').val(arc.timeout);
  $('#arcb10').val(arc.retry);
  if(arc.test == 1) {
    $("#arcb11").prop("checked", true);
  } else {
    $("#arcb11").prop("checked", false);
  }
  $('#arcb12').val(arc.time);
  $('#arcb13').val(arc.company);
  $('#arcb14').val(arc.pircamp);
  if(arc.gmt == 1) {
    $("#arcb15").prop("checked", true);
  } else {
    $("#arcb15").prop("checked", false);
  }
  if(arc.alarm == 1) {
    $("#arcb16").prop("checked", true);
  } else {
    $("#arcb16").prop("checked", false);
  }
  /*********** */
  if(ehome.type=="ipaddress"){
    $('#ehomeb1').val("ipaddress");
    $('#ehomeb2').val(ehome.ip);
  }
  else{
    $('#ehomeb1').val("hostname");
    $('#ehomeb2').val(ehome.hostname);
  }
  $('#ehomeb3').val(ehome.port);
  $('#ehomeb4').val(ehome.dev);
  $('#ehomeb5').val(ehome.key);
  if(ehome.registerStatus==1){
    $('#status-badge1').addClass('bg-success').text('Online');
  }
  else{
    $('#status-badge1').addClass('bg-danger').text('Offline');
  }
  $('#ehomeb7').val(ehome.network);
  if(ehome.test == 1) {
    $("#ehomeb8").prop("checked", true);
  } else {
    $("#ehomeb8").prop("checked", false);
  }
  $('#ehomeb9').val(ehome.time);
  if(protocol1.value=="EHome"){
    enterEditModeButton2b.disabled=false;
    alarmElements1.forEach(element => {
      element.classList.add("d-none");
    });
    
  }
  else{
    exitEditModeButton2b.classList.add("d-none");
    enterEditModeButton2b.classList.remove("d-none");
    saveAndCancelButtonContainer2b.classList.add("d-none");
    enterEditModeButton2b.disabled=true;
    alarmElements1.forEach(element => {
      element.classList.remove("d-none");
    });
  }
}

}
/****************************************** */
function saveInfo1(data) {

  
  data["serial"]=$("#serial3").val();
  console.log(data);
  $.ajax({
  url: "/update-arc",
  type: "POST",
  dataType: "json",
  contentType: "application/json",
  data: JSON.stringify(data),
  beforeSend: function() {
    swal.fire({
        html:'' ,
        showConfirmButton: false,
        allowOutsideClick: false,
        timerProgressBar: true,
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
      }
  return 1;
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

  return 0;
}