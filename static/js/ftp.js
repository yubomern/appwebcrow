$(".form2").hide();
var serial3="";
// Get the input field and search button elements
const input3 = document.getElementById('serial4');
const button3 = document.getElementById('search4');
button3.setAttribute('disabled', '');
// Add an input event listener to the input field
input3.addEventListener('input', function(event) {
  // Check if the value matches the specified pattern
  const isValid = event.target.validity.valid;

  // Toggle the invalid feedback and button disabled state
  if (isValid) {
    input3.classList.remove('is-invalid');
    button3.removeAttribute('disabled');
  } else {
    input3.classList.add('is-invalid');
    button3.setAttribute('disabled', '');
  }
});
// Add a click event listener to the document object
document.addEventListener('click', function(event) {
    // Check if the target of the event is the input field or any of its descendants
    const isInput = event.target === input3 || input3.contains(event.target);
  
    // If the target is the input field or any of its descendants, do nothing, otherwise, remove the is-invalid class
    if (!isInput) {
      input3.classList.remove('is-invalid');
    }
});
const enterEditModeButtonFTP = document.getElementById("enter-edit-modeFTP");
const exitEditModeButtonFTP = document.getElementById("exit-edit-modeFTP");
const saveAndCancelButtonContainerFTP = document.getElementById("save-cancel-buttons-containerFTP");
const ftpInputsAndSelects = document.querySelectorAll('input[id^="ftpp"], select[id^="ftpp"]');
const cancelButtonFTP = document.querySelector("#save-cancel-buttons-containerFTP button:first-child");
const saveButtonFTP = document.querySelector("#save-cancel-buttons-containerFTP button:last-child");
//const testContainerFTP = document.getElementById("testFTP");
//const testFTPbutton = document.getElementById("testFTPbutton");
let ftpInitialValues=[];
ftpInitialValues[0]={};
ftpInitialValues[1]={};
let ftpData = {};
//enter edit mode
enterEditModeButtonFTP.addEventListener("click", () => {
    // store initial values
    var selectedOption = $("#ftpID").val();
    ftpInputsAndSelects.forEach(element => {
    if (element.type === "checkbox") {
      ftpInitialValues[selectedOption-1][element.id]=element.checked;
    }else{
      ftpInitialValues[selectedOption-1][element.id] = element.value;}
    });
    //console.log(initialValues1);
    ftpEnabled();
    enterEditModeButtonFTP.classList.add("d-none");
    //testContainerFTP.classList.add("d-none");
    exitEditModeButtonFTP.classList.remove("d-none");
    saveAndCancelButtonContainerFTP.classList.remove("d-none");
});

//exit enter mode
exitEditModeButtonFTP.addEventListener("click", () => {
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
        saveButtonFTP.click();
      } else if (result.isDenied) {
       // Swal.fire('Changes are not saved', '', 'info')
       ftpDeclineChanges();
      }
       
      ftpInputsAndSelects.forEach(element => {
      element.disabled = true;
      
      });
      exitEditModeButtonFTP.classList.add("d-none");
      enterEditModeButtonFTP.classList.remove("d-none");
      //testContainerFTP.classList.remove("d-none");
      saveAndCancelButtonContainerFTP.classList.add("d-none");
    })
    
});
$('#show_passwordd1').click(function() {
  var passwordField = $('#ftpp7');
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
function ftpEnabled(){
  if(document.getElementById('ftpp1').checked){
    ftpInputsAndSelects.forEach(element => {
      element.disabled = false;
  });
  }
  else{
    ftpInputsAndSelects.forEach(element => {
      console.log(element.id);
      if(element.id!="ftpp1")
      element.disabled = true;
      else
      element.disabled = false;
  });
  }
}
$("#ftpp1").on('change', function() {
  ftpEnabled();
});
function ftpDeclineChanges(){
    // set values to initial values
    var selectedOption = $("#ftpID").val();
    ftpInputsAndSelects.forEach(element => {
     if (element.type === "checkbox") {
       element.checked=ftpInitialValues[selectedOption-1][element.id];
     }else{
     element.value = ftpInitialValues[selectedOption-1][element.id];}
   }); 
   ftpEnabled();
   ftpInputsAndSelects.forEach(element => {
    element.classList.remove('error');
    element.removeAttribute('title'); // Remove tooltip error message
  });
}

saveButtonFTP.addEventListener("click", () => {
    //arcSaveChanges();
    if(!document.getElementById('ftpp1').checked){
      ftpInputsAndSelects.forEach(element => {
        element.classList.remove('error');
        element.removeAttribute('title'); // Remove tooltip error message
      });
    }
    else{
    var test=true;
    var ftpp3Value = document.getElementById('ftpp3').value;//type
    var ftpp4Value = document.getElementById('ftpp4').value; //ip/hotname
    var ftpp4Input = document.getElementById('ftpp4');
    var ftpp5Value = document.getElementById('ftpp5').value; //port
    var ftpp5Input = document.getElementById('ftpp5');
    var ftpp7Input = document.getElementById('ftpp7'); //password
    var ftpp7Value = document.getElementById('ftpp7').value;
    var ftpp6Input = document.getElementById('ftpp6');//username
    var ftpp6Value = document.getElementById('ftpp6').value;
    var ftpp9Input = document.getElementById('ftpp9');//top
    var ftpp9Value = document.getElementById('ftpp9').value;
    var ftpp11Input = document.getElementById('ftpp11');//sub
    var ftpp11Value = document.getElementById('ftpp11').value;
    // Perform validation based on ftpp3 value
    if (ftpp3Value === "ipaddress") {
      // Validate ftpp4 as IP address
      if (!isValidIPAddress(ftpp4Value,ftpp4Input)) test=false;
    } 
      else if (ftpp3Value === "hostname") {
      // Validate ftpp4 as string between 1-64 characters
      if (!isValidHostName(ftpp4Value,ftpp4Input)) test=false;
    }
    if (!isValidPort(ftpp5Value,ftpp5Input)) test=false;
    if(!document.getElementById('ftpp2').checked){
      if (!isValidPassword(ftpp7Value,ftpp7Input,8,16)) test=false;
      if (!isValidName(ftpp6Value,ftpp6Input,1,32)) test=false;
    }
    else{
      ftpp6Input.classList.remove('error');
      ftpp6Input.removeAttribute('title'); // Remove tooltip error message
      ftpp7Input.classList.remove('error');
      ftpp7Input.removeAttribute('title'); // Remove tooltip error message
    }
    if(document.getElementById('ftpp13').value==1 && document.getElementById('ftpp8').value=="customize"){
      if (!isValidName(ftpp9Value,ftpp9Input,1,64)) test=false;
    }
    else{
      ftpp9Input.classList.remove('error');
      ftpp9Input.removeAttribute('title'); // Remove tooltip error message
    }
    if(document.getElementById('ftpp13').value==2 && document.getElementById('ftpp10').value=="customize"){
      if (!isValidName(ftpp11Value,ftpp11Input,1,64)) test=false;
    }
    else{
      ftpp11Input.classList.remove('error');
      ftpp11Input.removeAttribute('title'); // Remove tooltip error message
    }
    if(!test) return;
    }
    var ftp={}
    ftp["ftp"]={};
    ftp["ftp"]["id"]=document.getElementById('ftpID').value
    ftp["ftp"]["enabled"]=document.getElementById('ftpp1').checked;
    ftp["ftp"]["annoy"]=document.getElementById('ftpp2').checked;
    ftp["ftp"]["type"]=document.getElementById('ftpp3').value;

    if(ftp["ftp"]["type"]=="ipaddress"){

      ftp["ftp"]["ip"]=document.getElementById('ftpp4').value;
      ftp["ftp"]["hostname"]="";
    }
    else{
      ftp["ftp"]["ip"]="";
      ftp["ftp"]["hostname"]=document.getElementById('ftpp4').value;
    }
    
    ftp["ftp"]["port"]=document.getElementById('ftpp5').value;
    ftp["ftp"]["username"]=document.getElementById('ftpp6').value;
    ftp["ftp"]["password"]=document.getElementById('ftpp7').value;
    ftp["ftp"]["toprule"]=document.getElementById('ftpp8').value;
    ftp["ftp"]["top"]=document.getElementById('ftpp9').value;
    ftp["ftp"]["subrule"]=document.getElementById('ftpp10').value;
    ftp["ftp"]["sub"]=document.getElementById('ftpp11').value;
    ftp["ftp"]["protocol"]=document.getElementById('ftpp12').value;
    ftp["ftp"]["depth"]=document.getElementById('ftpp13').value;

    if(saveInfoFTP(ftp)){
      var selectedOption = $("#ftpID").val();
      ftpInputsAndSelects.forEach(element => {
      if (element.type === "checkbox") {
        ftpInitialValues[selectedOption-1][element.id]=element.checked;
      }else{
          ftpInitialValues[selectedOption-1][element.id] = element.value;}
      });
      }

});
cancelButtonFTP.addEventListener("click", () => {
    ftpDeclineChanges();
});
$("#search4").click(function(){
  /**** */
    $(".form2").hide();
    ftpInputsAndSelects.forEach(element => {
      element.disabled = true;
    });
    exitEditModeButtonFTP.classList.add("d-none");
    enterEditModeButtonFTP.classList.remove("d-none");
    saveAndCancelButtonContainerFTP.classList.add("d-none"); 

   /***** */
    $(this).attr("disabled", "disabled");
    var device={serial:$("#serial4").val()};
    //console.log($("#serial1").val());
    $.ajax({
    url: "/ftp-server",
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
          $(".form2").show();
          $("#ftpID").val(1);
          populateFTP(data[0]);
          ftpData=data;
          $("#search4").removeAttr("disabled");
          serial3=$("#serial4").val();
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

    $("#search4").removeAttr("disabled");
});
function populateFTP(data) {
  if(data.enabled == 1) {
    $("#ftpp1").prop("checked", true);
  } else {
    $("#ftpp1").prop("checked", false);
  }
  if(data.annoy == 1) {
    $("#ftpp2").prop("checked", true);
  } else {
    $("#ftpp2").prop("checked", false);
  }
  if(data.type=="ipaddress"){
    $('#ftpp3').val("ipaddress");
    $('#ftpp4').val(data.ip);
  }
  else{
    $('#ftpp3').val("hostname");
    $('#ftpp4').val(data.hostname);
  }
  $('#ftpp5').val(data.port);
  $('#ftpp6').val(data.username);
  $('#ftpp7').val(data.password);
  $('#ftpp8').val(data.toprule);
  $('#ftpp9').val(data.top);
  $('#ftpp10').val(data.subrule);
  $('#ftpp11').val(data.sub);
  $('#ftpp12').val(data.protocol);
  $('#ftpp13').val(data.depth);

}
//select option listen
$("#ftpID").on('change', function() {
  var selectedOption = $(this).val();
  if (selectedOption == "1") {
      populateFTP(ftpData[0]);
  } else if (selectedOption == "2") {
    populateFTP(ftpData[1]);
  }
  //ftpEnabled();
  ftpInputsAndSelects.forEach(element => {
    element.disabled = true;
    
  });
  exitEditModeButtonFTP.classList.add("d-none");
  enterEditModeButtonFTP.classList.remove("d-none");
  //testContainerFTP.classList.remove("d-none");
  saveAndCancelButtonContainerFTP.classList.add("d-none");
});
function saveInfoFTP(data) {
  data["serial"]=$("#serial4").val();
  console.log(data);
  $.ajax({
  url: "/update-ftp",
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
/*testFTPbutton.addEventListener("click", () => {
  //arcSaveChanges();
  var ftp={}
  ftp["ftp"]={};
  ftp["ftp"]["id"]=document.getElementById('ftpID').value
  ftp["ftp"]["annoy"]=document.getElementById('ftpp2').checked;
  ftp["ftp"]["type"]=document.getElementById('ftpp3').value;

  if(ftp["ftp"]["type"]=="ipaddress"){

    ftp["ftp"]["ip"]=document.getElementById('ftpp4').value;
    ftp["ftp"]["hostname"]="";
  }
  else{
    ftp["ftp"]["ip"]="";
    ftp["ftp"]["hostname"]=document.getElementById('ftpp4').value;
  }
  
  ftp["ftp"]["port"]=document.getElementById('ftpp5').value;
  ftp["ftp"]["username"]=document.getElementById('ftpp6').value;
  ftp["ftp"]["password"]=document.getElementById('ftpp7').value;
  ftp["ftp"]["toprule"]=document.getElementById('ftpp8').value;
  ftp["ftp"]["top"]=document.getElementById('ftpp9').value;
  ftp["ftp"]["subrule"]=document.getElementById('ftpp10').value;
  ftp["ftp"]["sub"]=document.getElementById('ftpp11').value;
  ftp["ftp"]["protocol"]=document.getElementById('ftpp12').value;
  ftp["ftp"]["depth"]=document.getElementById('ftpp13').value;

  saveInfoFTP1(ftp);

});
function saveInfoFTP1(data) {
  data["serial"]=$("#serial4").val();
  console.log(data);
  $.ajax({
  url: "/test-ftp",
  type: "POST",
  dataType: "json",
  contentType: "application/json",
  data: JSON.stringify(data),
  success: function(response) {
  // Handle success response from server
  if (!response) {
  console.error("Error: Response is empty.");
  return;
  }
  try {
  // Try to parse the response as JSON
  var data = JSON.parse(JSON.stringify(response));
 //cd  console.log(response);
  Swal.fire({
  title: data.status,
  //text: 'Do you want to continue',
  icon: 'success',
  confirmButtonText: 'Ok'
  })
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
}*/