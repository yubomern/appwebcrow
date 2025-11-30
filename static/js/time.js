// Get the input field and search button elements
const input5 = document.getElementById('serial5');
const button5 = document.getElementById('search5');
const enterEditModeButton3 = document.getElementById("enter-edit-mode3");
const exitEditModeButton3 = document.getElementById("exit-edit-mode3");
const saveAndCancelButtonContainer3 = document.getElementById("save-cancel-buttons-container3");
const inputsAndSelects3 = document.querySelectorAll('input[id^="timep"], select[id^="timep"]');
const cancelButton3= document.querySelector("#save-cancel-buttons-container3 button:first-child");
const saveButton3 = document.querySelector("#save-cancel-buttons-container3 button:last-child");
let initialValues3 = {};
const radioGroup = document.getElementsByName("timemode");
const timeZoneSelect = document.getElementById('timep1');
button5.setAttribute('disabled', '');
//Search
// Add an input event listener to the input field
button5.setAttribute('disabled', '');
input5.addEventListener('input', function(event) {
    // Check if the value matches the specified pattern
    const isValid = event.target.validity.valid;
  
    // Toggle the invalid feedback and button disabled state
    if (isValid) {
      input5.classList.remove('is-invalid');
      button5.removeAttribute('disabled');
    } else {
      input5.classList.add('is-invalid');
      button5.setAttribute('disabled', '');
    }
});
const td = new tempusDominus.TempusDominus(document.getElementById('timep7'), {
  localization: {
    locale: 'fr',
    format: 'YYYY-MM-DD HH:mm:ss',
  },
  display: {
    viewMode: "calendar",
    components: {
        decades: true,
        year: true,
        month: true,
        date: true,
        hours: true,
        minutes: true,
        seconds: true
    }
},
multipleDates: false
});



$(".form5").hide();
inputsAndSelects3.forEach(element => {
  element.disabled = true;
});
//enter edit mode
enterEditModeButton3.addEventListener("click", () => {
    // store initial values
    inputsAndSelects3.forEach(element => {
    if (element.type === "checkbox") {
      initialValues3[element.id]=element.checked;
    }else{
      initialValues3[element.id] = element.value;}
    });
    //console.log(initialValues1);
    inputsAndSelects3.forEach(element => {
      element.disabled = false;
    });

    /*check1.forEach(item=>{
      if(item.checked){
        document.getElementById(item.id.replace("ca","cb")).disabled=false;
      }
      else{
        document.getElementById(item.id.replace("ca","cb")).disabled=true;
      }
    });*/

    enterEditModeButton3.classList.add("d-none");
    exitEditModeButton3.classList.remove("d-none");
    saveAndCancelButtonContainer3.classList.remove("d-none");
});
//exit enter mode
exitEditModeButton3.addEventListener("click", () => {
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
        saveChanges3();
      } else if (result.isDenied) {
       // Swal.fire('Changes are not saved', '', 'info')
       declineChanges3();
      }
      inputsAndSelects3.forEach(element => {
        element.disabled = true;
      }); 
      exitEditModeButton3.classList.add("d-none");
      enterEditModeButton3.classList.remove("d-none");
      saveAndCancelButtonContainer3.classList.add("d-none");
    })
    
});
var serial5="";
$("#search5").click(function(){

    $(".form5").hide();
    inputsAndSelects3.forEach(element => {
    element.disabled = true;
    }); 
    exitEditModeButton3.classList.add("d-none");
    enterEditModeButton3.classList.remove("d-none");
    saveAndCancelButtonContainer3.classList.add("d-none");

    $(this).attr("disabled", "disabled");
    var device={serial:$("#serial5").val()};
    //console.log($("#serial2").val());
    $.ajax({
    url: "/sys-time",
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
          $(".form5").show();
          populateTime(data);
          $("#search5").removeAttr("disabled");
          serial5=$("#serial5").val();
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
function subtractTimeOffsets(str1, str2) {
  const sign1 = str1[0];
  const sign2 = str2[0];

  const hours1 = parseInt(str1.substring(1, 4));
  const minutes1 = parseInt(str1.substring(5, 7));

  const hours2 = parseInt(str2.substring(1, 4));
  const minutes2 = parseInt(str2.substring(5, 7));

  const totalMinutes1 = (sign1 === '+' ? 1 : -1) * (hours1 * 60 + minutes1);
  const totalMinutes2 = (sign2 === '+' ? 1 : -1) * (hours2 * 60 + minutes2);

  const resultTotalMinutes = totalMinutes1 - totalMinutes2;

  const resultSign = resultTotalMinutes >= 0 ? '+' : '-';
  const resultHours = Math.floor(Math.abs(resultTotalMinutes) / 60);
  const resultMinutes = Math.abs(resultTotalMinutes) % 60;

  const result = `${resultSign}${resultHours.toString().padStart(2, '0')}:${resultMinutes.toString().padStart(2, '0')}`;
  return result;
}
function DSTenabled(){
  var liElements = document.querySelectorAll('li');
  if(document.getElementById('timep8').checked){
    for (var i = 0; i < liElements.length; i++) {
      var li = liElements[i];
      if (li.classList.contains("dst")) {
        li.classList.remove("d-none");
      }
    }
  }
  else{
    for (var i = 0; i < liElements.length; i++) {
      var li = liElements[i];
      if (li.classList.contains("dst")) {
        li.classList.add("d-none");
    }
    }
  }
}
document.getElementById('timep8').addEventListener('change', function(event) {
  DSTenabled();

});
function populateTime(data) {
  var data1=data.local.split('T')[1];;
  var localDateTime=data.local.split('T')[0]+' ';
  if(data1.includes('+'))
  localDateTime+=data1.split('+')[0];
  if(data1.includes('-'))
  localDateTime+=data1.split('-')[0];
  $('#axprotime').val(localDateTime);
  const localTime = data.local;
  const timezone = data.zone;
  td.dates.formatInput = function(date) { {return moment(date).format('YYYY-MM-DD HH:mm:ss') } }
  var DateTimeVal = moment(localDateTime, 'YYYY-MM-DD HH:mm:ss').toDate();
  td.dates.setValue(tempusDominus.DateTime.convert(DateTimeVal));
  
  const localOffsetHours = localTime.substring(19, 25);
  
  if(!timezone.includes("DST")){
    $("#timep8").prop("checked", false);
    $('#timep1').val(localOffsetHours);
    
  }
  else{
    $("#timep8").prop("checked", true);
    var dst=timezone.split('DST');
    const timeZoneOffsetHours =dst[1].substring(0, 5);
    $('#timep1').val(subtractTimeOffsets(localOffsetHours,'+'+timeZoneOffsetHours));
    $('#timep17').val(timeZoneOffsetHours);
    var debut=dst[1].split(',')[1];
    var fin=dst[1].split(',')[2];
    $('#timep9').val(debut.split('.')[0].substring((1)));
    $('#timep10').val(debut.split('.')[1]);
    $('#timep11').val(debut.split('.')[2].split('/')[0]);
    $('#timep12').val(debut.split('/')[1].substring(0,2));
    $('#timep13').val(fin.split('.')[0].substring((1)));
    $('#timep14').val(fin.split('.')[1]);
    $('#timep15').val(fin.split('.')[2].split('/')[0]);
    $('#timep16').val(fin.split('/')[1].substring(0,2));
  }
  if(data.mode=="manual"){
    document.getElementById('timep2').checked=false;
    document.getElementById('timep3').checked=true;
  }
  else{
    document.getElementById('timep2').checked=true;
    document.getElementById('timep3').checked=false;
  }
  $('#timep4').val(data.ip);
  $('#timep5').val(data.port);
  $('#timep6').val(data.interval);
  timeMode();
  DSTenabled();
  }
///cancel button
cancelButton3.addEventListener("click", () => {
    declineChanges3();
});
//save button
saveButton3.addEventListener("click", () => {
    saveChanges3();
});
function saveChanges3(){
  
  var mode=document.querySelector('input[name="timemode"]:checked').value;
  var param={
    serial:serial5,
    mode:mode,
    
  }
  var zone="CST";
  var timezone=document.getElementById('timep1').value;
  if(timezone.includes('-'))
    zone+='+'+timezone.substring(1)+':00';
  else if(timezone.includes('+'))
    zone+='-'+timezone.substring(1)+':00';
  if(document.getElementById('timep8').checked){
    zone+='DST'+document.getElementById('timep17').value+':00';
    zone+=',M'+document.getElementById('timep9').value+'.';
    zone+=document.getElementById('timep10').value+'.';
    zone+=document.getElementById('timep11').value+'/';
    zone+=document.getElementById('timep12').value+':00:00,M';
    zone+=document.getElementById('timep13').value+'.';
    zone+=document.getElementById('timep14').value+'.';
    zone+=document.getElementById('timep15').value+'/';
    zone+=document.getElementById('timep16').value+':00:00';
  }
  param["zone"]=zone
  if(mode=="NTP"){
    param["ip"]=document.getElementById('timep4').value;
    param["port"]=document.getElementById('timep5').value;
    param["interval"]=document.getElementById('timep6').value;
  }
  param["local"]=document.getElementById('timep7').value.replace(" ", "T");

  $.ajax({
    url: "/update-sys-time",
    type: "POST",
    dataType: "json",
    contentType: "application/json",
    data: JSON.stringify(param),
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
function declineChanges3(){
    // set values to initial values
    inputsAndSelects3.forEach(element => {
     if (element.type === "checkbox") {
       element.checked=initialValues3[element.id];
     }else{
     element.value = initialValues3[element.id];}
    });
    timeMode()
   
}
function timeMode(){
    const selectedValue = document.querySelector('input[name="timemode"]:checked').value;
    var liElements = document.querySelectorAll('li');
    if (selectedValue === "NTP") {
      for (var i = 0; i < liElements.length; i++) {
        var li = liElements[i];
        if (li.classList.contains("ntp")) {
          li.classList.remove("d-none");
        }
        else if (li.classList.contains("man")) {
          li.classList.add("d-none");
        }
      }
    } 
    else {
      for (var i = 0; i < liElements.length; i++) {
        var li = liElements[i];
        if (li.classList.contains("ntp")) {
          li.classList.add("d-none");
        }
        else if (li.classList.contains("man")) {
          li.classList.remove("d-none");
        }
      }
      updateTimeZone();
    }
}
for (const radioButton of radioGroup) {
    radioButton.addEventListener("change", function () {
      timeMode();
    });
}
function updateTimeZone() {
  const selectedTimeZone = timeZoneSelect.value;
  const currentTime = new Date();
  
  // Convert the current time to the selected time zone
  const timeZoneOffset = selectedTimeZone.substring(1, 6); // Extract the time zone offset
  const timeZoneOffsetMinutes = parseInt(timeZoneOffset.split(':')[0]) * 60 + parseInt(timeZoneOffset.split(':')[1]);
  const adjustedTime = new Date(currentTime.getTime() + timeZoneOffsetMinutes * 60 * 1000);
  
  // Set the adjusted time as the value of the time picker
  console.log(adjustedTime);
  td.dates.setValue(tempusDominus.DateTime.convert(adjustedTime));
}

// Listen for changes in the selected time zone
timeZoneSelect.addEventListener('change', updateTimeZone);