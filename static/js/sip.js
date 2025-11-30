$(".form3").hide();
var serial4="";
// Get the input field and search button elements
const input4 = document.getElementById('serial5');
const button4 = document.getElementById('search5');
button4.setAttribute('disabled', '');
// Add an input event listener to the input field
input4.addEventListener('input', function(event) {
  // Check if the value matches the specified pattern
  const isValid = event.target.validity.valid;

  // Toggle the invalid feedback and button disabled state
  if (isValid) {
    input4.classList.remove('is-invalid');
    button4.removeAttribute('disabled');
  } else {
    input4.classList.add('is-invalid');
    button4.setAttribute('disabled', '');
  }
});
// Add a click event listener to the document object
document.addEventListener('click', function(event) {
    // Check if the target of the event is the input field or any of its descendants
    const isInput = event.target === input4 || input4.contains(event.target);
  
    // If the target is the input field or any of its descendants, do nothing, otherwise, remove the is-invalid class
    if (!isInput) {
      input4.classList.remove('is-invalid');
    }
});
const enterEditModeButtonSIP = document.getElementById("enter-edit-modeSIP");
const exitEditModeButtonSIP = document.getElementById("exit-edit-modeSIP");
const saveAndCancelButtonContainerSIP = document.getElementById("save-cancel-buttons-containerSIP");
const sipInputsAndSelects = document.querySelectorAll('input[id^="sipp"], select[id^="sipp"]');
const cancelButtonSIP = document.querySelector("#save-cancel-buttons-containerSIP button:first-child");
const saveButtonSIP = document.querySelector("#save-cancel-buttons-containerSIP button:last-child");
const radioGroup = document.getElementsByName("sipprotocol");
//const testContainerSIP = document.getElementById("testSIP");
//const testSIPbutton = document.getElementById("testSIPbutton");
let sipInitialValues = {};
let sipData = {};
//enter edit mode
enterEditModeButtonSIP.addEventListener("click", () => {
    // store initial values
    sipInputsAndSelects.forEach(element => {
    if (element.type === "checkbox" || element.type === "radio") {
      sipInitialValues[element.id]=element.checked;
    }else{
        sipInitialValues[element.id] = element.value;}
    });
    //console.log(initialValues1);
    sipEnabled();
    enterEditModeButtonSIP.classList.add("d-none");
    //testContainerSIP.classList.add("d-none");
    exitEditModeButtonSIP.classList.remove("d-none");
    saveAndCancelButtonContainerSIP.classList.remove("d-none");
});
//exit enter mode
exitEditModeButtonSIP.addEventListener("click", () => {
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
        saveButtonSIP.click();
      } else if (result.isDenied) {
       // Swal.fire('Changes are not saved', '', 'info')
       sipDeclineChanges();
      }
       
      sipInputsAndSelects.forEach(element => {
      element.disabled = true;
      
      });
      exitEditModeButtonSIP.classList.add("d-none");
      enterEditModeButtonSIP.classList.remove("d-none");
      //testContainerSIP.classList.remove("d-none");
      saveAndCancelButtonContainerSIP.classList.add("d-none");
    })
    
});
$('#show_passwordd2').click(function() {
  var passwordField = $('#sipp8');
  var passwordFieldType = passwordField.attr('type');
  if (passwordFieldType === 'password') {
  passwordField.attr('type', 'text');
  $(this).html('<i class="bi bi-eye-slash-fill"></i>');
  } else {
  passwordField.attr('type', 'password');
  $(this).html('<i class="bi bi-eye-fill"></i>');
  }
});
//enblade checkbox
function sipEnabled(){
  if(document.getElementById('sipp1').checked){
    sipInputsAndSelects.forEach(element => {
      element.disabled = false;
  });
  }
  else{
    sipInputsAndSelects.forEach(element => {
      if(element.id!="sipp1")
      element.disabled = true;
      else 
      element.disabled = false;
  });
  }
}
function sipProtocol(){
  const selectedValue = document.querySelector('input[name="sipprotocol"]:checked').value;
  var liElements = document.querySelectorAll('li');
  if (selectedValue === "SIP") {
    for (var i = 0; i < liElements.length; i++) {
      var li = liElements[i];
      if (li.classList.contains("sip")) {
        li.classList.remove("d-none");
      }
    }
  } 
  else {
    for (var i = 0; i < liElements.length; i++) {
      var li = liElements[i];
      if (li.classList.contains("sip")) {
        li.classList.add("d-none");
    }
    }
  }
}

for (const radioButton of radioGroup) {
  radioButton.addEventListener("change", function () {
    const selectedValue = document.querySelector('input[name="sipprotocol"]:checked').value;
    var liElements = document.querySelectorAll('li');
    if (selectedValue === "SIP") {
      for (var i = 0; i < liElements.length; i++) {
        var li = liElements[i];
        if (li.classList.contains("sip")) {
          li.classList.remove("d-none");
        }
      }
    } else {
      for (var i = 0; i < liElements.length; i++) {
        var li = liElements[i];
        if (li.classList.contains("sip")) {
          li.classList.add("d-none");
      }
      }
    }
  });
}
$("#sipp1").on('change', function() {
  sipEnabled();
});
function sipDeclineChanges(){
    // set values to initial values
    sipInputsAndSelects.forEach(element => {
     if (element.type === "checkbox" || element.type === "radio") {
       element.checked=sipInitialValues[element.id];
     }else{
     element.value = sipInitialValues[element.id];}
   }); 
   sipEnabled();
   sipProtocol();
   sipInputsAndSelects.forEach(element => {
    element.classList.remove('error');
    element.removeAttribute('title'); // Remove tooltip error message
  });
}

saveButtonSIP.addEventListener("click", () => {
    //arcSaveChanges();
    var test=true;
    var protocol=document.querySelector('input[name="sipprotocol"]:checked').value;
    if(!document.getElementById('sipp1').checked){
      sipInputsAndSelects.forEach(element => {
        element.classList.remove('error');
        element.removeAttribute('title'); // Remove tooltip error message
      });
    }
    else{
      if(protocol==="SIP"){
        var sipp2Value = document.getElementById('sipp2').value;//type
        var sipp3Value = document.getElementById('sipp3').value; //ip/hotname
        var sipp3Input = document.getElementById('sipp3');
        var sipp4Value = document.getElementById('sipp4').value;
        var sipp4Input = document.getElementById('sipp4');
        var sipp5Value = document.getElementById('sipp5').value;
        var sipp5Input = document.getElementById('sipp5');
        var sipp8Input = document.getElementById('sipp8'); //password
        var sipp8Value = document.getElementById('sipp8').value;
        var sipp7Input = document.getElementById('sipp7');//username
        var sipp7Value = document.getElementById('sipp7').value;
        if (sipp2Value === "ipAddress") {
          // Validate sipp4 as IP address
          if (!isValidIPAddress(sipp3Value,sipp3Input)) test=false;
        } 
          else if (sipp2Value === "hostName") {
          // Validate sipp4 as string between 1-64 characters
          if (!isValidHostName(sipp3Value,sipp3Input)) test=false;
        }
        if (!isValidPort(sipp4Value,sipp4Input)) test=false;
        if (!isValidPort(sipp5Value,sipp5Input)) test=false;
    
        if (!isValidPassword(sipp8Value,sipp8Input,2,16)) test=false;
        if (!isValidName(sipp7Value,sipp7Input,1,32)) test=false;
    
        }
        if(!test) return;
    }
  /*  var sipp5Value = document.getElementById('sipp5').value; //port
    var sipp5Input = document.getElementById('sipp5');
    var sipp7Input = document.getElementById('sipp7'); //password
    var sipp7Value = document.getElementById('sipp7').value;
    var sipp6Input = document.getElementById('sipp6');//username
    var sipp6Value = document.getElementById('sipp6').value;
    var sipp9Input = document.getElementById('sipp9');//top
    var sipp9Value = document.getElementById('sipp9').value;
    var sipp11Input = document.getElementById('sipp11');//sub
    var sipp11Value = document.getElementById('sipp11').value;*/
    // Perform validation based on sipp3 value

    
    
    var sip={}
    sip["sip"]={};
    sip["sip"]["enabled"]=document.getElementById('sipp1').checked;
    sip["sip"]["type"]=document.getElementById('sipp2').value;
    if(sip["sip"]["type"]=="ipAddress"){

      sip["sip"]["ip"]=document.getElementById('sipp3').value;
      sip["sip"]["hostname"]="";
    }
    else{
      sip["sip"]["ip"]="";
      sip["sip"]["hostname"]=document.getElementById('sipp3').value;
    }
    
    sip["sip"]["lport"]=document.getElementById('sipp4').value;
    sip["sip"]["rport"]=document.getElementById('sipp5').value;
    sip["sip"]["exp"]=document.getElementById('sipp6').value;
    sip["sip"]["username"]=document.getElementById('sipp7').value;
    sip["sip"]["password"]=document.getElementById('sipp8').value;
    sip["sip"]["register"]=sipData.register;
    sip["sip"]["protocol"]=protocol;
    sip["sip"]["mode"]=document.getElementById('sipp9').value;
    sip["sip"]["siren"]=document.getElementById('sipp10').value;
    saveInfoSIP(sip);

});
cancelButtonSIP.addEventListener("click", () => {
    sipDeclineChanges();
});
$("#search5").click(function(){
  /**** */
    $(".form3").hide();
    sipInputsAndSelects.forEach(element => {
      element.disabled = true;
    });
    exitEditModeButtonSIP.classList.add("d-none");
    enterEditModeButtonSIP.classList.remove("d-none");
    saveAndCancelButtonContainerSIP.classList.add("d-none"); 

   /***** */
    $(this).attr("disabled", "disabled");
    var device={serial:$("#serial5").val()};
    //console.log($("#serial1").val());
    $.ajax({
    url: "/sip-server",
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
          $(".form3").show();
          populateSIP(data);
          sipData=data;
          $("#search5").removeAttr("disabled");
          serial4=$("#serial5").val();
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

    $("#search5").removeAttr("disabled");
});
function populateSIP(data) {
  if(data.enabled == 1) {
    $("#sipp1").prop("checked", true);
  } else {
    $("#sipp1").prop("checked", false);
  }
  document.querySelector('#status-badge1').classList.remove("bg-success");
  document.querySelector('#status-badge1').classList.remove("bg-danger");
  if(data.register==1){
    $('#status-badge1').addClass('bg-success').text('Online');
    
  }
  else{
    $('#status-badge1').addClass('bg-danger').text('Offline');

  }
  if(data.type=="ipAddress"){
    $('#sipp2').val("ipAddress");
    $('#sipp3').val(data.ip);
  }
  else{
    $('#sipp2').val("hostName");
    $('#sipp3').val(data.hostname);
  }
  $('#sipp4').val(data.lport);
  $('#sipp5').val(data.rport);
  $('#sipp6').val(data.exp);
  $('#sipp7').val(data.username);
  $('#sipp8').val(data.password);
  if(data.twoway){
    $('#sipp9').val(data.mode);
    var select=$('#sipp10');
    select.empty();
    var supp=data.supp;
    var siren=data.siren;
    for(var i=0;i<supp.length;i++){
        var option = $('<option></option>');
        option.text('Siren '+supp[i]); 
        option.val(supp[i]);
        select.append(option); 
    }
    $('#sipp10').val(data.siren);
    var liElements = document.querySelectorAll('li');
    if(data.protocol=="SIP"){
      document.getElementById('sippp1').checked=true;
      document.getElementById('sippp2').checked=false;
      document.getElementById('sippp3').checked=false;
      for (var i = 0; i < liElements.length; i++) {
        var li = liElements[i];
        if (li.classList.contains("sip")) {
            li.classList.remove("d-none");
        }
      }
    }
    else if(data.protocol=="EZVIZSDK"){
      document.getElementById('sippp1').checked=false;
      document.getElementById('sippp2').checked=true;
      document.getElementById('sippp3').checked=false;
      for (var i = 0; i < liElements.length; i++) {
        var li = liElements[i];
        if (li.classList.contains("sip")) {
            li.classList.add("d-none");
        }
      }
    }
    else if(data.protocol=="ISUP"){
      document.getElementById('sippp1').checked=false;
      document.getElementById('sippp2').checked=false;
      document.getElementById('sippp3').checked=true;
      for (var i = 0; i < liElements.length; i++) {
        var li = liElements[i];
        if (li.classList.contains("sip")) {
            li.classList.add("d-none");
        }
      }
    }
  }


}

function saveInfoSIP(data) {
  data["serial"]=$("#serial5").val();
  console.log(data);
  $.ajax({
  url: "/update-sip",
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
  success: function(response) {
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
  error: function(xhr, status, error) {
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

  return 0;
}
