// Get the input field and search button elements
const input7 = document.getElementById('serial7');
const button7 = document.getElementById('search7');
//const buttonSave = document.getElementById('saveBtn1');
button7.setAttribute('disabled', '');
var addCard = $('.add-card');
// Add an input event listener to the input field
input7.addEventListener('input', function(event) {
    // Check if the value matches the specified pattern
    const isValid = event.target.validity.valid;
  
    // Toggle the invalid feedback and button disabled state
    if (isValid) {
      input7.classList.remove('is-invalid');
      button7.removeAttribute('disabled');
    } else {
      input7.classList.add('is-invalid');
      button7.setAttribute('disabled', '');
    }
});
var serial7="";
$("#search7").click(function(){
    $("#datatablesSimple7").DataTable().clear().draw();
    addCard.hide();
    $(this).attr("disabled", "disabled");
    var device={serial:$("#serial7").val()};
    
    $.ajax({
    url: "/card",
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
            $("#search7").removeAttr("disabled");
            serial7=$("#serial7").val();
            addCard.show();
            Swal.fire({
            title: 'Pas de tag',
            //text: 'Do you want to continue',
            icon: 'info',
            confirmButtonText: 'Ok'
            })
        }
        else {
            populateDataTable7(response);
            $("#search7").removeAttr("disabled");
            serial7=$("#serial7").val();
            addCard.show();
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

    $("#search7").removeAttr("disabled");
});
var simpleTable7;
function populateDataTable7(data) {
    $("#datatablesSimple7").DataTable().clear().draw();
    simpleTable7=$('#datatablesSimple7').DataTable({
        "language": language,
        //paging: false,
        ordering: false,
        //info: false,
        //searching: false,
        scrollX: true,
        destroy: true,
        autoWidth: false,
    });
    simpleTable7.columns([7]).visible(false);
    $.each(data["card"], function (index, value) {
    $('#datatablesSimple7').dataTable().fnAddData([
        //row,
        /*1*/value.id,
             value.enabled?'Oui':'Non',
             value.serial,
             value.name,
             value.username,
             value.type,
             "<a id='edit7' class='edit' title='Modifier' data-toggle='tooltip'><i class='fa-solid fa-pen-to-square'></i></a>",
             data.users

    ]);
    });
}
// Edit row on edit button click
var tab;
var rowIndex ;
var data;
$(document).on("click", "#edit7", function(){
    tab=$(this);
    rowIndex = $(this).closest('tr').index();
    data = simpleTable7.columns([7]).data();
    document.getElementById('cardp1').value =$(this).parents("tr").find('td:nth-child(1)').text();
    document.getElementById('cardp6').value =$(this).parents("tr").find('td:nth-child(3)').text();
    $(this).parents("tr").find('td:nth-child(2)').text()=='Oui'?$("#cardp2").prop("checked", true):$("#cardp2").prop("checked", false);
    document.getElementById('cardp3').value =$(this).parents("tr").find('td:nth-child(4)').text();
    document.getElementById('cardp5').value =$(this).parents("tr").find('td:nth-child(6)').text();
    var user=$(this).parents("tr").find('td:nth-child(5)').text();
    var users=data[0][rowIndex];
    var select=$('#cardp4');
    select.empty();
    for(const key in users){
        if(users.hasOwnProperty(key)){
            var option = $('<option></option>');
            option.text(users[key]); 
            option.val(users[key]);
            select.append(option);
        }
    }
   /* for(var i=0;i<users.length;i++){
        var option = $('<option></option>');
        option.text(users[i]); 
        option.val(users[i]);
        select.append(option); 
    }*/
    document.getElementById('cardp4').value=user;
    openModal7();
});
function openModal7() {
    document.getElementById("backdrop7").style.display = "block"
    document.getElementById("exampleModal7").style.display = "block"
    document.getElementById("exampleModal7").classList.add("show");
    const closeButton = document.querySelector('#exampleModal7 .btn-close');
    const modal = new bootstrap.Modal(document.querySelector('#exampleModal7'));

    closeButton.addEventListener('click', function() {
    closeModal7();
    });
}
function closeModal7() {
    document.getElementById("backdrop7").style.display = "none"
    document.getElementById("exampleModal7").style.display = "none"
    document.getElementById("exampleModal7").classList.remove("show");
}
$("#saveBtn7").click(function(){
    var param={
    serial:serial7,
    id:document.getElementById('cardp1').value,
    enabled:document.getElementById('cardp2').checked,
    name:document.getElementById('cardp3').value,
    username:document.getElementById('cardp4').value,
    type:document.getElementById('cardp5').value,
    seq:document.getElementById('cardp6').value
    }
    $.ajax({
    url: "/update-card",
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
    Swal.fire({
    //title: 'Good Job!',
    //text: 'Do you want to continue',
    icon: 'success',
    confirmButtonText: 'Ok'
    })
    tab.parents("tr").find('td:nth-child(2)').text(param["enabled"]?"Yes":"No");
    tab.parents("tr").find('td:nth-child(4)').text(param["name"]);
    tab.parents("tr").find('td:nth-child(5)').text(param["username"]);
    tab.parents("tr").find('td:nth-child(6)').text(param["type"]);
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
      closeModal7();
  }
    });

});
$("#cancelBtn7").click(function(){
    closeModal7();
});
/****NEW SIREN *********** */
$(".add-card").click(function(){
    data = $('#datatablesSimple7').DataTable().columns([7]).data();
    var users=data[0][0];
    var select=$('#cardUser');
    select.empty();
    for(const key in users){
        if(users.hasOwnProperty(key)){
            var option = $('<option></option>');
            option.text(users[key]); 
            option.val(key);
            select.append(option);
        }
    }
    openModalCard();
});
function openModalCard() {
    document.getElementById("backdropCard").style.display = "block"
    document.getElementById("exampleModalCard").style.display = "block"
    document.getElementById("exampleModalCard").classList.add("show");
    const closeButton = document.querySelector('#exampleModalCard .btn-close');
    const modal = new bootstrap.Modal(document.querySelector('#exampleModalCard'));

    closeButton.addEventListener('click', function() {
    closeModalCard();
    });
}
function closeModalCard() {
    document.getElementById("backdropCard").style.display = "none"
    document.getElementById("exampleModalCard").style.display = "none"
    document.getElementById("exampleModalCard").classList.remove("show");
}
$("#saveBtnCard").click(function(){
    let timerInterval
    Swal.fire({
      title: 'Ajout d’une tag...',
      timerProgressBar: true,
      allowOutsideClick: false,
      allowEscapeKey: false,
       didOpen: () => {
        Swal.showLoading()

      }
    })
    var param={
    serial:serial7,
    userID:document.getElementById('cardUser').value,

    }

    $.ajax({
    url: "/add-card",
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
    error: function(xhr, status, error,response) {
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

    closeModalCard();

});
$("#cancelBtnCard").click(function(){

    closeModalCard();
});