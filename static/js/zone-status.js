var role = document.getElementById("myRole").textContent;
// Get the input field and search button elements
 const input10 = document.getElementById('serial10');
 const button10 = document.getElementById('search10');
 button10.setAttribute('disabled', '');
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
    input10.value=serialReq;
    button10.removeAttribute('disabled');
    getZonesStatus();
    
}
 // Add an input event listener to the input field
 input10.addEventListener('input', function(event) {
 // Check if the value matches the specified pattern
 const isValid = event.target.validity.valid;

 // Toggle the invalid feedback and button disabled state
 if (isValid) {
     input10.classList.remove('is-invalid');
     button10.removeAttribute('disabled');
 } else {
     input10.classList.add('is-invalid');
     button10.setAttribute('disabled', '');
 }
 });   
 var serial10="";
 function getZonesStatus(){
    $("#datatablesSimple10").DataTable().clear().draw();
 $(this).attr("disabled", "disabled");
 var device={serial:$("#serial10").val()};
 //console.log($("#serial1").val());
 $.ajax({
 url: "/zones-status",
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
    // console.log(data);
     //console.log(datatablesSimple10);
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
     $("#search10").removeAttr("disabled");
     serial10=$("#serial10").val();

     Swal.fire({
     title: 'Aucune zone',
     //text: 'Do you want to continue',
     icon: 'info',
     confirmButtonText: 'Ok'
     })
     }
     else {
         populateDataTable2(response);
         $("#search10").removeAttr("disabled");
         serial10=$("#serial10").val();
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

 $("#search10").removeAttr("disabled");
 }
 $("#search10").click(function(){
    getZonesStatus();
 });
 var t
 function populateDataTable2(data) {
     $("#datatablesSimple10").DataTable().clear().draw();
     
 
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
     var charge="";
     if(value.charge1=="normal"){
         charge='<span class="badge bg-success">'+value.charge+'% </span>';
     }
     else{
         charge='<span class="badge bg-danger">'+value.charge+'% </span>';
     }
     var bypass='';
     if(value.bypass==1){
        if(role<3)
        bypass='Bypassed <a class="bypass" title="Zone Bypass Recovery" data-toggle="tooltip" value="1" ><i class="fa fa-eye" aria-hidden="true"></i></a>';
        else  
        bypass='Bypassed';  
        }
     else{
        if(role<3)
        bypass='Bypass Recovered <a class="bypass" title="Zone Bypass" data-toggle="tooltip" value="0" ><i class="fa fa-eye-slash " aria-hidden="true"></i></a>';
        else
        bypass='Bypass Recovered';
    }
     $('#datatablesSimple10').dataTable().fnAddData( [
         //row,
         value.subsys,
         value.name,
         status,
         value.tamper? 'Ouvert':'Fermé',
         value.shield? 'Disabled':'Not Disabled',
         bypass,
         value.armed?'Armed':'Disarmed',
         value.isarming?'Oui':'Non',
         value.alarm?'Alarm':'No Alarm',
         charge,
         value.signal,
         value.temp,
         value.device,
         value.ver,
         detectorModels.hasOwnProperty(value.model)?detectorModels[value.model]:'',
         ]);

     row++;
     });
 
}

// Add a click event listener to the document object
document.addEventListener('click', function(event) {
// Check if the target of the event is the input field or any of its descendants
const isInput = event.target === input || input10.contains(event.target);

// If the target is the input field or any of its descendants, do nothing, otherwise, remove the is-invalid class
if (!isInput) {
input10.classList.remove('is-invalid');
}
}); 
var tab10;
$(document).on("click", ".bypass", function(){
tab10=$(this);
var value= $(this).attr("value");
var device={
serial:serial10,
id:$(this).parents("tr").find("td:nth-child(1)").text(),
cmd:value
}  
Swal.fire({
title: 'Êtes-vous sûr?',
text: value==1?"Recovery Bypass for a Zone":"Bypass a Zone",
icon: 'warning',
showCancelButton: true,
confirmButtonColor: '#3085d6',
cancelButtonColor: '#d33',
confirmButtonText: 'Oui'
}).then((result) => {
if (result.isConfirmed) {
shouldRefreshData=false;
$.ajax({
url: "/bypass-zone",
type: "POST",
dataType: "json",
contentType: "application/json",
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
 // Try to parse the response as JSON
 var data = JSON.parse(JSON.stringify(response));
 console.log(data);
 
 //console.log($(this).parents("tr").find("td:nth-child(1)").text());
 Swal.fire(
 
 'success'
 )
 //bypass recoverd
 if(value==1)
 tab10.parents("tr").find('td:nth-child(6)').html('Bypass Recovered <a class="bypass" title="Zone Bypass" data-toggle="tooltip" value="0" ><i class="fa fa-eye-slash " aria-hidden="true"></i></a>');
 //bypass
 else
 tab10.parents("tr").find('td:nth-child(6)').html('Bypassed <a class="bypass" title="Zone Bypass Recovery" data-toggle="tooltip" value="1" ><i class="fa fa-eye" aria-hidden="true"></i></a>');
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

