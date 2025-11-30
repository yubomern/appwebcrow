// Get the input field and search button elements
const input = document.getElementById('serial1');
const button = document.getElementById('search1');
const inputSiren = document.getElementById('sirenSerial');
const buttonSiren = document.getElementById('saveBtnSiren');
const buttonSave = document.getElementById('saveBtn1');
const inputsAndSelects = document.querySelectorAll('input[id^="sirenp"], select[id^="sirenp"], ul#sirenp5');
var addSiren = $('.add-siren');
let initialValues = {};
button.setAttribute('disabled', '');
// Add an input event listener to the input field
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
buttonSiren.setAttribute('disabled', '');
// Add an input event listener to the input field
inputSiren.addEventListener('input', function(event) {
    // Check if the value matches the specified pattern
    const isValid = event.target.validity.valid;
  
    // Toggle the invalid feedback and button disabled state
    if (isValid) {
      inputSiren.classList.remove('is-invalid');
      buttonSiren.removeAttribute('disabled');
    } else {
      inputSiren.classList.add('is-invalid');
      buttonSiren.setAttribute('disabled', '');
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

var serial1="";
$("#search1").click(function(){
    $("#datatablesSimple").DataTable().clear().draw();
    addSiren.hide();
    $(this).attr("disabled", "disabled");
    var device={serial:$("#serial1").val()};
    
    $.ajax({
    url: "/siren",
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
            $("#search1").removeAttr("disabled");
            serial1=$("#serial1").val();
            addSiren.show();
            Swal.fire({
            title: 'Pas de sirène',
            //text: 'Do you want to continue',
            icon: 'info',
            confirmButtonText: 'Ok'
            })
        }
        else {
            populateDataTable1(response);
            $("#search1").removeAttr("disabled");
            serial1=$("#serial1").val();
            addSiren.show();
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
var simpleTable;
function populateDataTable1(data) {
    $("#datatablesSimple").DataTable().clear().draw();
    simpleTable=$('#datatablesSimple').DataTable({
        "language": language,
        //paging: false,
        ordering: false,
        //info: false,
        //searching: false,
        scrollX: true,
        destroy: true,
        autoWidth: false
      });
    simpleTable.columns([8,9,10,11,12,13,14,15,16,17,18,19,20]).visible(false);
    var row = 1;
   
    $.each(data.siren, function (index, value) {
   
    $('#datatablesSimple').dataTable().fnAddData( [
        //row,
        /*1*/value.id,/*0 */
        /*2*/value.serial,/*1*/
        /*3*/value.name,/*2*/
        /*4*/value.related ? "Linked":"Not Linked",/*3*/
        /*5*/value.volume,/*4*/
        /*6*/value.location,/*5*/
        /*7*/value.color,/*6*/
        /*8*/"<a id='edit' class='edit' title='Modifier' data-toggle='tooltip'><i class='fa-solid fa-pen-to-square'></i></a>",
       /* <a id='delete' class='delete' title='Supprimer' data-toggle='tooltip'><i class='fas fa-trash'></i></a>",
         <a class='test' title='Test' data-toggle='tooltip'><i class='fa fa-bell'></i></a> ",
        */
         /*0*/value.alarm,/*8*/
        /*1*/value.bindicator,/*9*/
        /*2*/value.buzz,/*10*/
        /*3*/value.buzzer,/*11*/
        /*4*/value.cindicator,/*12*/
        /*5*/value.disarm,/*13*/
        /*6*/value.heart,/*14*/
        /*7*/value.intercom,/*15*/
        /*8*/value.interdu,/*16*/
        /*9*/value.led,/*17*/
        /*10*/value.sounder,/*18*/
        /*11*/value.subsys,/*19*/
        /*12*/value.support/*20*/
        ]);

    row++;
    });
    //Add new mdels
    var select=$('#sirenType');
    select.empty();
    const selectElement = document.getElementById("sirenType");
    $.each(data.models, function (index, value) {
        if (sirenModels.hasOwnProperty(value)) {
            const option = document.createElement("option");
            option.value = value;
            option.textContent = sirenModels[value];
            selectElement.appendChild(option);
        }
    });
}
// Edit row on edit button click
var tab;
var rowIndex ;
var data;
$(document).on("click", "#edit", function(){

buttonSave.removeAttribute('disabled');
tab=$(this);
rowIndex = $(this).closest('tr').index();
// Retrieve the data from columns 8 to 20
data = simpleTable.columns([8,9,10,11,12,13,14,15,16,17,18,19,20]).data();
document.getElementById('sirenp1').value =$(this).parents("tr").find('td:nth-child(1)').text();
document.getElementById('sirenp2').value =$(this).parents("tr").find('td:nth-child(2)').text();
document.getElementById('sirenp3').value =$(this).parents("tr").find('td:nth-child(3)').text();
document.getElementById('sirenp4').value =$(this).parents("tr").find('td:nth-child(6)').text();
document.getElementById('sirenp6').value =$(this).parents("tr").find('td:nth-child(5)').text();
document.getElementById('sirenp7').value =data[10][rowIndex];
data[9][rowIndex] ? $("#sirenp9").prop("checked", true):$("#sirenp9").prop("checked", false);
data[3][rowIndex] ? $("#sirenp10").prop("checked", true):$("#sirenp10").prop("checked", false);
data[2][rowIndex] ? $("#sirenp11").prop("checked", true):$("#sirenp11").prop("checked", false);
data[5][rowIndex] ? $("#sirenp12").prop("checked", true):$("#sirenp12").prop("checked", false);
data[0][rowIndex] ? $("#sirenp13").prop("checked", true):$("#sirenp13").prop("checked", false);
data[1][rowIndex] ? $("#sirenp14").prop("checked", true):$("#sirenp14").prop("checked", false);
data[4][rowIndex] ? $("#sirenp15").prop("checked", true):$("#sirenp15").prop("checked", false);
data[7][rowIndex] ? $("#sirenp16").prop("checked", true):$("#sirenp16").prop("checked", false);
document.getElementById('sirenp17').value =data[8][rowIndex];
document.getElementById('sirenp18').value =data[6][rowIndex];
var ul = $('#sirenp5'); // Get the UL element
ul.empty(); // Remove any existing LI elements

var support =data[12][rowIndex];
var subsys =data[11][rowIndex];

for (var i = 0; i < support.length; i++) {
    var isChecked = subsys.includes(support[i]); // Check if the current support value is in the subsys array
  
    var li = $('<li>'); // Create a new LI element
    var label = $('<label>'); // Create a new label element
    var input = $('<input>').attr({
      type: 'checkbox',
      name: 'sirenp5[]',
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
   inputsAndSelects.forEach(element => {
    if (element.tagName === "UL") {
        const checkboxes = element.querySelectorAll('input[type="checkbox"]');
        initialValues[element.id] = {};
        checkboxes.forEach(cb => {
          initialValues[element.id][cb.id] = cb.checked;
        });
      }
    else if (element.type === "checkbox") {
      initialValues[element.id]=element.checked;
    }else{
      initialValues[element.id] = element.value;}
    });
    openModal();
});
function openModal() {
    document.getElementById("backdrop1").style.display = "block"
    document.getElementById("exampleModal1").style.display = "block"
    document.getElementById("exampleModal1").classList.add("show");
    const closeButton = document.querySelector('#exampleModal1 .btn-close');
    const modal = new bootstrap.Modal(document.querySelector('#exampleModal1'));

    closeButton.addEventListener('click', function() {
    closeModal();
    });
}
function closeModal() {
    document.getElementById("backdrop1").style.display = "none"
    document.getElementById("exampleModal1").style.display = "none"
    document.getElementById("exampleModal1").classList.remove("show");
}
$("#saveBtn1").click(function(){
    var param={
    serial:serial1,
    id:document.getElementById('sirenp1').value,
    name:document.getElementById('sirenp3').value,
    location:document.getElementById('sirenp4').value,
 
    volume:document.getElementById('sirenp6').value,
    sounder:document.getElementById('sirenp7').value,
    led:document.getElementById('sirenp9').checked,
    buzzer:document.getElementById('sirenp10').checked,
    buzz:document.getElementById('sirenp11').checked,
    disarm:document.getElementById('sirenp12').checked,
    alarm:document.getElementById('sirenp13').checked,
    bindicator:document.getElementById('sirenp14').checked,
    cindicator:document.getElementById('sirenp15').checked,
    intercom:document.getElementById('sirenp16').checked,
    interdu:document.getElementById('sirenp17').value,
    heart:document.getElementById('sirenp18').value,
    }
    var checkedIds = [];
    var checkboxes = $('#sirenp5 input[type=checkbox]');
    checkboxes.each(function() {
    if (this.checked) {
        checkedIds.push(this.id);
    }
    });
    param["subsys"]=checkedIds;
    $.ajax({
    url: "/update-siren",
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
    tab.parents("tr").find('td:nth-child(5)').text(param["volume"]);
    simpleTable.cell(rowIndex,18).data(document.getElementById('sirenp7').value );
    document.getElementById('sirenp9').checked ? simpleTable.cell(rowIndex,17).data(1):simpleTable.cell(rowIndex,17).data(0);
    document.getElementById('sirenp10').checked ? simpleTable.cell(rowIndex,11).data(1):simpleTable.cell(rowIndex,11).data(0);
    document.getElementById('sirenp11').checked ? simpleTable.cell(rowIndex,10).data(1):simpleTable.cell(rowIndex,10).data(0);
    document.getElementById('sirenp12').checked ? simpleTable.cell(rowIndex,13).data(1):simpleTable.cell(rowIndex,13).data(0);
    document.getElementById('sirenp13').checked ? simpleTable.cell(rowIndex,8).data(1):simpleTable.cell(rowIndex,8).data(0);
    document.getElementById('sirenp14').checked ? simpleTable.cell(rowIndex,9).data(1):simpleTable.cell(rowIndex,9).data(0);
    document.getElementById('sirenp15').checked ? simpleTable.cell(rowIndex,12).data(1):simpleTable.cell(rowIndex,12).data(0);
    document.getElementById('sirenp16').checked ?simpleTable.cell(rowIndex,15).data(1):simpleTable.cell(rowIndex,15).data(0);
    simpleTable.cell(rowIndex,16).data(document.getElementById('sirenp17').value);
    simpleTable.cell(rowIndex,14).data(document.getElementById('sirenp18').value);
    const arrOfNum = checkedIds.map(str => {
    return parseInt(str, 10);
    });
    simpleTable.cell(rowIndex,19).data(arrOfNum);
    // Redraw the table
    simpleTable.draw();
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

});
$("#cancelBtn1").click(function(){
    inputsAndSelects.forEach(element => {
        if (element.tagName === "UL") {
            const checkboxes = element.querySelectorAll('input[type="checkbox"]');
            checkboxes.forEach(cb => {
                cb.checked=initialValues[element.id][cb.id];
            });
        }
        else if (element.type === "checkbox") {
            element.checked=initialValues[element.id];
        }else{
        element.value = initialValues[element.id];}
    });
    closeModal();
});
$(document).on("click", ".test", function(){
    tab=$(this);
    Swal.fire({
        title: 'Siren Test?',
        text: "If the siren is triggered and makes sounds, it indicates that the siren is working normally",
        icon: 'warning',
        showCancelButton: true,
        cancelButtonText: 'Annuler',
        confirmButtonColor: '#3085d6',
        cancelButtonColor: '#d33',
        confirmButtonText: 'OK!'
      }).then((result) => {
        if (result.isConfirmed) {
            param={
                id:tab.parents("tr").find('td:nth-child(1)').text(),
                serial:serial1
            }
            $.ajax({
                url: "/siren-test",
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
                console.log(response);
                Swal.fire({
                //title: 'Good Job!',
                //text: 'Do you want to continue',
                icon: 'success',
                confirmButtonText: 'Ok'
                })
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
        }
      })
});
/****NEW SIREN *********** */
$(".add-siren").click(function(){
    openModalSiren();
});
function openModalSiren() {
    inputSiren.value="";
    inputSiren.classList.remove('is-invalid');
    document.getElementById("backdropSiren").style.display = "block"
    document.getElementById("exampleModalSiren").style.display = "block"
    document.getElementById("exampleModalSiren").classList.add("show");
    const closeButton = document.querySelector('#exampleModalSiren .btn-close');
    const modal = new bootstrap.Modal(document.querySelector('#exampleModalSiren'));

    closeButton.addEventListener('click', function() {
    closeModalSiren();
    });
}
function closeModalSiren() {
    document.getElementById("backdropSiren").style.display = "none"
    document.getElementById("exampleModalSiren").style.display = "none"
    document.getElementById("exampleModalSiren").classList.remove("show");
}
$("#saveBtnSiren").click(function(){
    let timerInterval
    Swal.fire({
      title: 'Ajout d’une sirène...',
      timerProgressBar: true,
      allowOutsideClick: false,
      allowEscapeKey: false,
       didOpen: () => {
        Swal.showLoading()

      }
    })
    var param={
    serial:serial1,
    serialSiren:document.getElementById('sirenSerial').value,
    type:document.getElementById('sirenType').value,

    }

    $.ajax({
    url: "/add-siren",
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

    closeModalSiren();

});
$("#cancelBtnSiren").click(function(){

    closeModalSiren();
});
/***Delete************** */
 // Delete row on delete button click
 $(document).on("click", "#delete", function(){
  var index = $(this).closest("tr").index();
  var user={
      serial:serial1,
      id:$(this).parents("tr").find("td:nth-child(1)").text()
  }  
  var deleteButton = $(this); 
  Swal.fire({
  title: 'Êtes-vous sûr?',
  //text: "You won't be able to revert this!",
  icon: 'warning',
  showCancelButton: true,
  cancelButtonText: 'Annuler',
  confirmButtonColor: '#3085d6',
  cancelButtonColor: '#d33',
  confirmButtonText: 'Oui, supprimez-le !'
  }).then((result) => {
  if (result.isConfirmed) {
      shouldRefreshData=false;
      $.ajax({
      url: "/delete-siren",
      type: "POST",
      dataType: "json",
      contentType: "application/json",
      data: JSON.stringify(user),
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
         // console.log(data);
          
          //console.log($(this).parents("tr").find("td:nth-child(1)").text());
          Swal.fire(
          //'Deleted!',
          //'User has been deleted.',
          'success'
          )
          $("#datatablesSimple").DataTable().row(index).remove().draw();
          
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

  }
  
  })
  
});
const keypadSelect=document.getElementById('keypadp18');
const sirenSelect=document.getElementById('sirenp18');
const heartArray = [
  60, 120, 180, 240, 300, 360, 420, 480, 540, 600, 660, 720,
  780, 840, 900, 960, 1020, 1080, 1140, 1200, 1260, 1320,
  1380, 1440, 1500, 1560, 1620, 1680, 1740, 1800
];
heartArray.forEach((seconds) => {
  const option = document.createElement('option');
  option.value = seconds;
  option.textContent =  Math.floor(seconds / 60) + ' min';
  sirenSelect.appendChild(option);
  /*** */
  const option1 = document.createElement('option');
  option1.value = seconds;
  option1.textContent =  Math.floor(seconds / 60) + ' min';
  keypadSelect.appendChild(option1);
});