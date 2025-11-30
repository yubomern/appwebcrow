// Get the input field and search button elements
const input6 = document.getElementById('serial6');
const button6 = document.getElementById('search6');
const buttonSave6 = document.getElementById('saveBtn6');
var addKeypad = $('.add-keypad');
const inputkeypad = document.getElementById('keypadSerial');
const buttonkeypad = document.getElementById('saveBtnKeypad');
button6.setAttribute('disabled', '');
// Add an input event listener to the input field
input6.addEventListener('input', function(event) {
  // Check if the value matches the specified pattern
  const isValid = event.target.validity.valid;

  // Toggle the invalid feedback and button disabled state
  if (isValid) {
    input6.classList.remove('is-invalid');
    button6.removeAttribute('disabled');
  } else {
    input6.classList.add('is-invalid');
    button6.setAttribute('disabled', '');
  }
});
buttonkeypad.setAttribute('disabled', '');
// Add an input event listener to the input field
inputkeypad.addEventListener('input', function(event) {
    // Check if the value matches the specified pattern
    const isValid = event.target.validity.valid;
  
    // Toggle the invalid feedback and button disabled state
    if (isValid) {
      inputkeypad.classList.remove('is-invalid');
      buttonkeypad.removeAttribute('disabled');
    } else {
      inputkeypad.classList.add('is-invalid');
      buttonkeypad.setAttribute('disabled', '');
    }
})
// Function to enable/disable keypadTime inputs based on checkbox state
function updateKeypadTimeInputs() {
    if (document.getElementById('keypadp23').checked) {
        document.querySelectorAll('.keypadTime').forEach(input => {
        input.removeAttribute('disabled');
      });
    } else {
        document.querySelectorAll('.keypadTime').forEach(input => {
        input.setAttribute('disabled', 'disabled');
      });
    }
}
document.getElementById('keypadp23').addEventListener('change', updateKeypadTimeInputs);
// Function to convert time to 24-hour format
function convertTo24HourFormat(time) {
    const parts = time.split(':');
    const hours = parseInt(parts[0]);
    const minutes = parseInt(parts[1]);
    return `${hours.toString().padStart(2, '0')}:${minutes.toString().padStart(2, '0')}`;
}

var serial6="";
$("#search6").click(function(){
    $("#datatablesSimple6").DataTable().clear().draw();
    addKeypad.hide();
    $(this).attr("disabled", "disabled");
    var device={serial:$("#serial6").val()};
    
    $.ajax({
    url: "/keypad",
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
        else if(response.status==3){
            $("#search6").removeAttr("disabled");
            serial6=$("#serial6").val();
            addKeypad.show();
            Swal.fire({
            title: 'Pas de clavier',
            //text: 'Do you want to continue',
            icon: 'info',
            confirmButtonText: 'Ok'
            })
        }
        else {
            populateDataTable6(response);
            $("#search6").removeAttr("disabled");
            serial6=$("#serial6").val();
            addKeypad.show();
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

    $("#search6").removeAttr("disabled");
});
var simpleTable6;
function populateDataTable6(data) {
    $("#datatablesSimple6").DataTable().clear().draw();
    simpleTable6=$('#datatablesSimple6').DataTable({
        "language": language,
        //paging: false,
        ordering: false,
        //info: false,
        //searching: false,
        scrollX: true,
        destroy: true,
        autoWidth: false
      });
    simpleTable6.columns([6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26]).visible(false);
    var row = 1;
   
    $.each(data.keypad, function (index, value) {
   
    $('#datatablesSimple6').dataTable().fnAddData( [
        //row,
        /*1*/value.id,/*0*/
        /*2*/value.seq,/*1*/
        /*3*/value.name,/*2*/
        /*4*/value.related ? "Linked":"Not Linked",/*3*/
        /*5*/value.attr,/*4*/
        /*6*/"<a id='edit6' class='edit' title='Modifier' data-toggle='tooltip'><i class='fa-solid fa-pen-to-square'></i></a>",
        /* <a class='delete' title='Supprimer' data-toggle='tooltip'><i class='fas fa-trash'></i></a>\
         <a class='test' title='Test' data-toggle='tooltip'><i class='fa fa-bell'></i></a> ",
        */
       /*0*/value.black,/*6*/
        /*1*/value.wake,/*7*/
         /*2*/value.subsys,/*8*/
        /*3*/value.suppsys,/*9*/
        /*4*/value.alarmv,/*10*/
        /*5*/value.mute,/*11*/
        /*6*/value.armby,/*12*/
        /*7*/value.armw,/*13*/
        /*8*/value.heart,/*14*/
        /*9*/value.ex,/*15*/
        /*10*/value.timeID,/*16*/
        /*11*/value.enabled,/*17*/
        /*12*/value.begin,/*18*/
        /*13*/value.end,/*19*/
        /*14*/value.active,/*20*/
        /*15*/value.alarmbu,/*21*/
        /*16*/value.button,/*22*/
        /*17*/value.company,/*23*/
        /*18*/value.phone,/*24*/
        /*19*/value.operation, /*25*/
        /*20*/value.arma /*26*/
        

        ]);

    row++;
    });
    //Add new mdels
    var select=$('#keypadType');
    select.empty();
    const selectElement = document.getElementById("keypadType");
    $.each(data.models, function (index, value) {
        if (keypadModels.hasOwnProperty(value)) {
            const option = document.createElement("option");
            option.value = value;
            option.textContent = keypadModels[value];
            selectElement.appendChild(option);
        }
    });
}
// Edit row on edit button click
var tab;
var rowIndex ;
var data;
$(document).on("click", "#edit6", function(){

buttonSave.removeAttribute('disabled');
tab=$(this);
rowIndex = $(this).closest('tr').index();
// Retrieve the data from columns 8 to 20
data = simpleTable6.columns([6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26]).data();
document.getElementById('keypadp1').value =$(this).parents("tr").find('td:nth-child(1)').text();
document.getElementById('keypadp2').value =$(this).parents("tr").find('td:nth-child(2)').text();
document.getElementById('keypadp3').value =$(this).parents("tr").find('td:nth-child(3)').text();
document.getElementById('keypadp4').value =data[19][rowIndex];
document.getElementById('keypadp6').value =data[20][rowIndex];
data[4][rowIndex] ? $("#keypadp9").prop("checked", true):$("#keypadp9").prop("checked", false);
data[5][rowIndex] ? $("#keypadp10").prop("checked", true):$("#keypadp10").prop("checked", false);
data[6][rowIndex] ? $("#keypadp11").prop("checked", true):$("#keypadp11").prop("checked", false);
data[7][rowIndex] ? $("#keypadp12").prop("checked", true):$("#keypadp12").prop("checked", false);
data[14][rowIndex] ? $("#keypadp13").prop("checked", true):$("#keypadp13").prop("checked", false);
data[15][rowIndex] ? $("#keypadp14").prop("checked", true):$("#keypadp14").prop("checked", false);
data[16][rowIndex] ? $("#keypadp16").prop("checked", true):$("#keypadp16").prop("checked", false);
document.getElementById('keypadp17').value =data[1][rowIndex];
document.getElementById('keypadp19').value =data[0][rowIndex];
document.getElementById('keypadp20').value =data[9][rowIndex];
document.getElementById('keypadp18').value =data[8][rowIndex];
document.getElementById('keypadp21').value =data[17][rowIndex];
document.getElementById('keypadp22').value =data[18][rowIndex];
data[11][rowIndex] ? $("#keypadp23").prop("checked", true):$("#keypadp23").prop("checked", false);
document.getElementById('keypadp24').value=data[12][rowIndex];
document.getElementById('keypadp25').value=data[13][rowIndex];
updateKeypadTimeInputs();
var ul = $('#keypadp5'); // Get the UL element
ul.empty(); // Remove any existing LI elements

var support =data[3][rowIndex];
var subsys =data[2][rowIndex];

for (var i = 0; i < support.length; i++) {
    var isChecked = subsys.includes(support[i]); // Check if the current support value is in the subsys array
  
    var li = $('<li>'); // Create a new LI element
    var label = $('<label>'); // Create a new label element
    var input = $('<input>').attr({
      type: 'checkbox',
      name: 'keypadp5[]',
      id:support[i],
      value:support[i],
      class: 'form-check-input',
      checked: isChecked // Set the checked property based on whether or not the support value is in the subsys array
    }); // Create a new checkbox input element
  
    label.append(input); // Append the checkbox input element to the label
    label.append(' Partition ' + support[i]); // Append the support value to the label
    li.append(label); // Append the label to the LI element
    ul.append(li); // Append the LI element to the UL list
}
openModal6();
});
function openModal6() {
    document.getElementById("backdrop6").style.display = "block"
    document.getElementById("exampleModal6").style.display = "block"
    document.getElementById("exampleModal6").classList.add("show");
    const closeButton = document.querySelector('#exampleModal6 .btn-close');
    const modal = new bootstrap.Modal(document.querySelector('#exampleModal6'));

    closeButton.addEventListener('click', function() {
    closeModal6();
    });
}
function closeModal6() {
    document.getElementById("backdrop6").style.display = "none"
    document.getElementById("exampleModal6").style.display = "none"
    document.getElementById("exampleModal6").classList.remove("show");
}
$("#cancelBtn6").click(function(){
    closeModal6();
});
$("#saveBtn6").click(function(){
    var param={
    serial:serial6,
    id:document.getElementById('keypadp1').value,
    name:document.getElementById('keypadp3').value,
    operation:document.getElementById('keypadp4').value,
    arma:document.getElementById('keypadp6').value,
    wake:document.getElementById('keypadp17').value,
    back:document.getElementById('keypadp19').value,
    ex:document.getElementById('keypadp20').value,
    company:document.getElementById('keypadp21').value,
    phone:document.getElementById('keypadp22').value,
    heart:document.getElementById('keypadp18').value,
    alarmv:document.getElementById('keypadp9').checked,
    mute:document.getElementById('keypadp10').checked,
    armby:document.getElementById('keypadp11').checked,
    armw:document.getElementById('keypadp12').checked,
    active:document.getElementById('keypadp13').checked,
    alarmbu:document.getElementById('keypadp14').checked,
    button:document.getElementById('keypadp16').checked,
    enabled:  document.getElementById('keypadp23').checked,
    end:convertTo24HourFormat(document.getElementById('keypadp25').value),
    begin:convertTo24HourFormat(document.getElementById('keypadp24').value),
    timeID:data[10][rowIndex] 
}
    var checkedIds = [];
    var checkboxes = $('#keypadp5 input[type=checkbox]');
    checkboxes.each(function() {
    if (this.checked) {
        checkedIds.push(this.id);
    }
    });
    param["subsys"]=checkedIds;
    $.ajax({
    url: "/update-keypad",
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
    tab.parents("tr").find('td:nth-child(3)').text(param["name"]);
    simpleTable6.cell(rowIndex,6).data(param["back"]);
    simpleTable6.cell(rowIndex,7).data(param["wake"]);
    simpleTable6.cell(rowIndex,14).data(param["heart"]);
    simpleTable6.cell(rowIndex,15).data(param["ex"]);
    simpleTable6.cell(rowIndex,16).data(param["timeID"]);
    simpleTable6.cell(rowIndex,18).data(param["begin"]);
    simpleTable6.cell(rowIndex,19).data(param["end"]);
    simpleTable6.cell(rowIndex,25).data(param["operation"]);
    simpleTable6.cell(rowIndex,23).data(param["company"]);
    simpleTable6.cell(rowIndex,24).data(param["phone"]);
    simpleTable6.cell(rowIndex,26).data(param["arma"]);
    param["alarmv"]? simpleTable6.cell(rowIndex,10).data(1):simpleTable6.cell(rowIndex,10).data(0);
    param["mute"]? simpleTable6.cell(rowIndex,11).data(1):simpleTable6.cell(rowIndex,11).data(0);
    param["armby"]? simpleTable6.cell(rowIndex,12).data(1):simpleTable6.cell(rowIndex,12).data(0);
    param["armw"]? simpleTable6.cell(rowIndex,13).data(1):simpleTable6.cell(rowIndex,13).data(0);
    param["active"]? simpleTable6.cell(rowIndex,20).data(1):simpleTable6.cell(rowIndex,20).data(0);
    param["alarmbu"]? simpleTable6.cell(rowIndex,21).data(1):simpleTable6.cell(rowIndex,21).data(0);
    param["button"]? simpleTable6.cell(rowIndex,22).data(1):simpleTable6.cell(rowIndex,22).data(0);
    param["enabled"]? simpleTable6.cell(rowIndex,17).data(1):simpleTable6.cell(rowIndex,17).data(0);
    
    const arrOfNum = checkedIds.map(str => {
    return parseInt(str, 10);
    });
    simpleTable6.cell(rowIndex,8).data(arrOfNum);
    // Redraw the table
    simpleTable6.draw();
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
      closeModal6();
  }
    });

});
/****NEW KEYPAD *********** */
$(".add-keypad").click(function(){
    openModalKeypad();
});
function openModalKeypad() {
    inputkeypad.value="";
    inputkeypad.classList.remove('is-invalid');
    document.getElementById("backdropKeypad").style.display = "block"
    document.getElementById("exampleModalKeypad").style.display = "block"
    document.getElementById("exampleModalKeypad").classList.add("show");
    const closeButton = document.querySelector('#exampleModalKeypad .btn-close');
    const modal = new bootstrap.Modal(document.querySelector('#exampleModalKeypad'));

    closeButton.addEventListener('click', function() {
    closeModalKeypad();
    });
}
function closeModalKeypad() {
    document.getElementById("backdropKeypad").style.display = "none"
    document.getElementById("exampleModalKeypad").style.display = "none"
    document.getElementById("exampleModalKeypad").classList.remove("show");
}
$("#saveBtnKeypad").click(function(){
    let timerInterval
    Swal.fire({
      title: 'Ajout d’un clavier...',
      timerProgressBar: true,
      allowOutsideClick: false,
      allowEscapeKey: false,
       didOpen: () => {
        Swal.showLoading()

      }
    })
    var param={
    serial:serial6,
    serialKeypad:document.getElementById('keypadSerial').value,
    type:document.getElementById('keypadType').value,

    }

    $.ajax({
    url: "/add-keypad",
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
    // Try to parse the response as JSON
    //var data = JSON.parse(JSON.stringify(response));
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
    else if(response.output==3){
        Swal.fire({
        title: 'Échec de l\'opération',
        //text: 'Do you want to continue',
        icon: 'error',
        confirmButtonText: 'Ok'
        })
    }
    else{
    Swal.fire({
    //title: 'Good Job!',
    //text: 'Do you want to continue',
    icon: 'success',
    confirmButtonText: 'Ok'
    })
    }
    // Handle the parsed JSON data
    } catch (e) {
    // Handle the case where the response body contains invalid JSON data
    console.error("Error parsing JSON response:", e);
    }
    },
    error: function(xhr, status, error,response) {Swal.close();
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
    title:xhr.responseText,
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

    closeModalKeypad();

});
$("#cancelBtnKeypad").click(function(){

    closeModalKeypad();
});