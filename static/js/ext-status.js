// Get the input field and search button elements
const input = document.getElementById('serial1');
const button = document.getElementById('search1');
const input6 = document.getElementById('serial6');
const button6 = document.getElementById('search6');
button.setAttribute('disabled', '');
button6.setAttribute('disabled', '');
 ///Serial REQ
 function getParameterByName(name, url) {
    if (!url) url = window.location.href;
    name = name.replace(/[\[\]]/g, '\\$&');
    var regex = new RegExp('[?&]' + name + '(=([^&#]*)|&|#|$)'),
        results = regex.exec(url);
    if (!results) return null;
    if (!results[2]) return '';
    return decodeURIComponent(results[2].replace(/\+/g, ' '));
}
serialReq=getParameterByName('serial');
if(serialReq){
    input.value=serialReq;
    button.removeAttribute('disabled');
    input6.value=serialReq;
    button6.removeAttribute('disabled');
    getdata1();
    getdata2();
    
}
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
function getdata1(){
    $("#datatablesSimple").DataTable().clear().draw();

    $(this).attr("disabled", "disabled");
    var device={serial:$("#serial1").val()};
    
    $.ajax({
    url: "/siren-status",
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
}
var serial1="";
$("#search1").click(function(){
    getdata1();
});
var simpleTable;
function populateDataTable1(data) {
    $("#datatablesSimple").DataTable().clear().draw();
    
   
    var row = 1;
   
    $.each(data, function (index, value) {
    var status="";
    if(value.status=="on"){
        status='<span class="badge bg-success">'+value.status+'</span>';
    }
    else if(value.status=="off"){
        status='<span class="badge bg-danger">'+value.status+'</span>';
    }
    else{
        status='<span class="badge bg-warning text-dark">'+value.status+'</span>'
    }
    $('#datatablesSimple').dataTable().fnAddData( [
        //row,
        /*1*/value.id,
        /*2*/value.serial,
        /*3*/value.name,
            status,
            value.tamper?'Ouvert':'Fermé',
            value.charge,
            value.signal,
            sirenModels.hasOwnProperty(value.model)?sirenModels[value.model]:'',
            value.main? 'Connecté':'Déconnecté',
            value.intercom? 'Activé':'Désactivé',
            value.temp,
            value.repeater? 'Oui':'Non',
            value.version,
            value.device,
            value.abnormal? 'Oui':'Non'
        
        ]);

    row++;
    });
}
/*************************************** */
//keypad
function getdata2(){
    $("#datatablesSimple6").DataTable().clear().draw();

    $(this).attr("disabled", "disabled");
    var device={serial:$("#serial6").val()};
    
    $.ajax({
    url: "/keypad-status",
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
}
var serial6="";
$("#search6").click(function(){
    getdata2();
});
var simpleTable6;
function populateDataTable6(data) {
    $("#datatablesSimple6").DataTable().clear().draw();
    
   
    var row = 1;
   
    $.each(data, function (index, value) {
    var status="";
    if(value.status=="online"){
        status='<span class="badge bg-success">Online</span>';
    }
    else if(value.status=="offline"){
        status='<span class="badge bg-danger">Offline</span>';
    }
    else{
        status='<span class="badge bg-warning text-dark">'+value.status+'</span>'
    }
    $('#datatablesSimple6').dataTable().fnAddData( [
        //row,
        /*1*/value.id,
        /*2*/value.seq,
        /*3*/value.name,
            status,
            value.tamper?'Ouvert':'Fermé',
            value.chargev,
            value.signal,
            keypadModels.hasOwnProperty(value.model)?keypadModels[value.model]:'',
            value.temp,
            value.via? 'Oui':'Non',
            value.version,
            value.no,
            value.abnormal? 'Oui':'Non'
        
        ]);

    row++;
    });
}