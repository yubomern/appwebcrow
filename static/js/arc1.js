$(".form1").hide();
var serial2="";
var protocolARC=document.getElementById("arca3");
var enabledARC=document.getElementById("arca1");
var dataARC={};
// Get the input field and search button elements
const input2 = document.getElementById('serial3');
const button2 = document.getElementById('search3');
button2.setAttribute('disabled', '');
//ARC1
const enterEditModeButton1a = document.getElementById("enter-edit-mode1a");
const exitEditModeButton1a = document.getElementById("exit-edit-mode1a");
const saveAndCancelButtonContainer1a = document.getElementById("save-cancel-buttons-container1a");
const arcInputsAndSelects = document.querySelectorAll('input[id^="arca"], select[id^="arca"]');
const alarmElements = document.querySelectorAll('li[id^="larca"]:not(#larca0):not(#larca1):not(#larca2):not(#larca3):not(#larca5):not(#larca6)');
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
    exitARC();
    exitEhome();
    if ($(this).attr('id')=="btnARC1") populateARC(0);
    else if ($(this).attr('id')=="btnARC2") populateARC(1);
});
function populateARC(i){
    if(dataARC.arc[i].id==i+1 && dataARC.ehome[i].id==i+1){
        $('#idARC').val(i+1);
        var arc=dataARC.arc[i];
        var ehome=dataARC.ehome[i];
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
        if($('#idARC').value==1){
          document.getElementById("larca2").classList.add("d-none");
        }
        else{
          document.getElementById("larca2").classList.remove("d-none");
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
        /*if(arc.alarm == 1) {
          $("#arca16").prop("checked", true);
        } else {
          $("#arca16").prop("checked", false);
        }*/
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
        document.querySelector('#status-badge').classList.remove("bg-success");
        document.querySelector('#status-badge').classList.remove("bg-danger");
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
        if(protocolARC.value=="EHome"){
          enterEditModeButton2a.disabled=false;
          alarmElements.forEach(element => {
            element.classList.add("d-none");
          });
    
        }
        else{
          alarmElements.forEach(element => {
            element.classList.remove("d-none");
          });
          enterEditModeButton2a.disabled=true;
        }
        if(i==0){
          document.getElementById("larca2").classList.add("d-none");;
        }
        else{
          document.getElementById("larca2").classList.remove("d-none");;
        }
      }
}
function protocolSelect(){
    if(protocolARC.value=="EHome"){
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
        if (enterEditModeButton2a.classList.contains("d-none"))
          exitEhome();
            
        /*exitEditModeButton2a.classList.add("d-none");
        enterEditModeButton2a.classList.remove("d-none");
        saveAndCancelButtonContainer2a.classList.add("d-none");*/
    }
    
}
function enableCheck(){
    if(document.getElementById('arca1').checked){
        arcInputsAndSelects.forEach(element => {
            element.disabled = false;
        });
        protocolSelect();
    }
    else {
        //arcDeclineChanges();
        protocolSelect();
        $("#arca1").prop("checked", false);
        arcInputsAndSelects.forEach(element => {
            if(element.id!="arca1")
              element.disabled = true;
        });
        /*ehomeInputsAndSelects.forEach(element => {
            element.disabled = true;
        });*/
        //enterEditModeButton2a.disabled=true;
        if (enterEditModeButton2a.classList.contains("d-none"))
          exitEhome();
          //ehomeDeclineChanges();
        /*exitEditModeButton2a.classList.add("d-none");
        enterEditModeButton2a.classList.remove("d-none");
        saveAndCancelButtonContainer2a.classList.add("d-none");*/
        
    }
}
function arcDeclineChanges(){
    // set values to initial values
    arcInputsAndSelects.forEach(element => {
    if (element.type === "checkbox") {
        element.checked=arcInitialValues[element.id];
    }
    else{
    element.value = arcInitialValues[element.id];
    }
    });
    protocolSelect();
    enableCheck();
}
function ehomeDeclineChanges(){
  // set values to initial values
  ehomeInputsAndSelects.forEach(element => {
  if (element.type === "checkbox") {
      element.checked=ehomeInitialValues[element.id];
  }
  else{
  element.value = ehomeInitialValues[element.id];}
  });
}
function exitARC(){
  if (enterEditModeButton1a.classList.contains("d-none"))
      arcDeclineChanges();
  arcInputsAndSelects.forEach(element => {
      element.disabled = true;
  });
  exitEditModeButton1a.classList.add("d-none");
  enterEditModeButton1a.classList.remove("d-none");
  saveAndCancelButtonContainer1a.classList.add("d-none");
}
function exitEhome(){
  if (enterEditModeButton2a.classList.contains("d-none"))
    ehomeDeclineChanges();
  ehomeInputsAndSelects.forEach(element => {
      element.disabled = true;
  });
  exitEditModeButton2a.classList.add("d-none");
  enterEditModeButton2a.classList.remove("d-none");
  saveAndCancelButtonContainer2a.classList.add("d-none");
}
function saveInfo2(data) {
  data["serial"]=$("#serial3").val();
  //console.log(data);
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
  return true;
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
  return true;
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
  }
  });

  return false;
  }
enterEditModeButton1a.addEventListener("click", () => {
  // store initial values
  arcInputsAndSelects.forEach(element => {
  if (element.type === "checkbox") {
    arcInitialValues[element.id]=element.checked;
  }else{
      arcInitialValues[element.id] = element.value;}
  });
  arcInputsAndSelects.forEach(element => {
      element.disabled = false;
  });
  protocolSelect();
  enableCheck();
  console.log("fff")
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
      exitARC();
      } else if (result.isDenied) {
      /*// Swal.fire('Changes are not saved', '', 'info')
      arcDeclineChanges();
      }
      arcInputsAndSelects.forEach(element => {
      element.disabled = true;

      });
      exitEditModeButton1a.classList.add("d-none");
      enterEditModeButton1a.classList.remove("d-none");
      saveAndCancelButtonContainer1a.classList.add("d-none");*/
      exitARC();
      }
  })
    
});
//save button
//ARC1
saveButton1a.addEventListener("click", () => {
  //arcSaveChanges();
  var arc={}
  arc["arc"]={};
  arc["arc"]["id"]=document.getElementById('idARC').value;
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
  //arc["arc"]["alarm"]=document.getElementById('arca16').checked;
  if(saveInfo2(arc)){
    // store initial values
    arcInputsAndSelects.forEach(element => {
      if (element.type === "checkbox") {
        arcInitialValues[element.id]=element.checked;
      }else{
          arcInitialValues[element.id] = element.value;}
      });
      arcInputsAndSelects.forEach(element => {
          element.disabled = false;
    });
  /*arcInputsAndSelects.forEach(element => {
  element.disabled = true;

  });
  exitEditModeButton1a.classList.add("d-none");
  enterEditModeButton1a.classList.remove("d-none");
  saveAndCancelButtonContainer1a.classList.add("d-none");*/
  }
  

});
cancelButton1a.addEventListener("click", () => {
    arcDeclineChanges();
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
    console.log("hhhhh");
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
        exitEhome();
        } else if (result.isDenied) {
        /*// Swal.fire('Changes are not saved', '', 'info')
        ehomeDeclineChanges();
        }
        ehomeInputsAndSelects.forEach(element => {
        element.disabled = true;
        });
        exitEditModeButton2a.classList.add("d-none");
        enterEditModeButton2a.classList.remove("d-none");
        saveAndCancelButtonContainer2a.classList.add("d-none");*/
        exitEhome();
    }
    })
    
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
    if(saveInfo2(ehome)){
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
        /*ehomeInputsAndSelects.forEach(element => {
        element.disabled = true;
        });
        exitEditModeButton2a.classList.add("d-none");
        enterEditModeButton2a.classList.remove("d-none");
        saveAndCancelButtonContainer2a.classList.add("d-none");*/
    }
});
cancelButton2a.addEventListener("click", () => {
    ehomeDeclineChanges();
});
protocolARC.addEventListener('change',function(event){
    protocolSelect();
});
$("#arca1").on('change', function() {
    enableCheck();
});
$("#search3").click(function(){
    /**** */
      $(".form1").hide();
      arcInputsAndSelects.forEach(element => {
        element.disabled = true;
      });
      ehomeInputsAndSelects.forEach(element => {
        element.disabled = true;
      });
      exitEditModeButton1a.classList.add("d-none");
      enterEditModeButton1a.classList.remove("d-none");
      saveAndCancelButtonContainer1a.classList.add("d-none"); 
      exitEditModeButton2a.classList.add("d-none");
      enterEditModeButton2a.classList.remove("d-none");
      saveAndCancelButtonContainer2a.classList.add("d-none");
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
            dataARC=data;
            populateARC(0);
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
