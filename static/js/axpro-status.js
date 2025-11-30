// Get the input field and search button elements
const input9 = document.getElementById('serial9');
const button9 = document.getElementById('search9');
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
var serialReq=getParameterByName('serial');
if(serialReq){
    input9.value=serialReq;
    button9.removeAttribute('disabled');
    getAxproStatus();
    
}

// Add an input event listener to the input field
input9.addEventListener('input', function(event) {
// Check if the value matches the specified pattern
const isValid = event.target.validity.valid;

// Toggle the invalid feedback and button disabled state
if (isValid) {
    input9.classList.remove('is-invalid');
    button9.removeAttribute('disabled');
} else {
    input9.classList.add('is-invalid');
    button9.setAttribute('disabled', '');
}
});
function format(d) {
    var str='';
// `d` is the original data object for the row
if (d.length > 0) {
// Loop through the ARC data and add it to the child row
var str='<table cellpadding="5" cellspacing="0" border="0" style="padding-left:50px;">';
$.each(d, function (arcIndex, arcValue) {
    str+='<tr>' +
    '<td> ARC ID: '+arcValue.id+'</td>' +
    '<td>État: ' +
     arcValue.status +
    '</td>' +
    '</tr>' 
});
str+='</table>';
}

return str;
}
function expandArcInfo(btn) {
    var row = $(btn).closest('tr');
    var data = $('#datatablesSimplee').DataTable().row(row).data();
    var arc = data[11]; // get the arc data from the row data

    if (row.child.isShown()) {
        // if the child row is already open, close it
        row.child.hide();
        $(btn).text('View Arc Info');
    } else {
        // if the child row is not open, create and open it
        var arcTable = '<table class="table"><thead><tr><th>ID</th><th>État</th></tr></thead><tbody>';

        $.each(arc, function (index, value) {
            arcTable += '<tr><td>' + value.id + '</td><td>' + value.status + '</td></tr>';
        });

        arcTable += '</tbody></table>';

        row.child(arcTable).show();
        $(btn).text('Hide Arc Info');
    }
}

    
var serial9="";
function getAxproStatus(){
    $("#datatablesSimplee").DataTable().clear().draw();
$(this).attr("disabled", "disabled");
var device={serial:$("#serial9").val()};
//console.log($("#serial9").val());
$.ajax({
url: "/device-status",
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
        populateDataTable(response);
        $("#search9").removeAttr("disabled");
        serial9=$("#serial9").val();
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

$("#search9").removeAttr("disabled");
}
$("#search9").click(function(){
    getAxproStatus();
});
var t
function populateDataTable(data) {
t = $("#datatablesSimplee").DataTable();
t.clear().draw();

var row = 1;
var data1=[];
data1.push(data);
$.each(data1, function (index, value) {
    var batteryStatus = value.battery.split('//');
    var batteryPercent = batteryStatus[1];
    var batteryBadge = (batteryStatus[0].toLowerCase() === 'normal') ? 
                '<span class="badge bg-success">' + batteryPercent+'%' + '</span>' : 
                '<span class="badge bg-danger">' + batteryPercent+'%' + '</span>';
    var rowData = [
    value.client,
    value.tamper?'Ouvert':'Fermé',
    value.acc?'Connecté':'Déconnecté',
    batteryBadge,
    value.wired,
    value.wifi,
    value.wsignal,
    value.wname,
    value.mobile,
    value.msignal,
    value.cloud,
    value.arc.length > 0 ? '<button class=" btn btn-info btn-sm details-control">Centre récepteur d’alarmes</button>':'',
    value.r3+'dBM/'+value.rx+'dBM'
];

    var rowNode = t.row.add(rowData).draw().node();
    if (value.arc.length > 0) {
    //$(rowNode).find("td:eq(0)").addClass("details-control");
    var childRow = t.row(rowNode).child(format(value.arc));
    $(childRow.node()).addClass("child-row");
    }

});
}
// Add click event listener for child rows
$(document).on('click', '.details-control', function () {
var tr = $(this).closest('tr');
var row = t.row(tr);

if (row.child.isShown()) {
// This row is already open - close it
row.child.hide();
$(tr).removeClass('shown');
} else {
// Open this row
row.child.show();
//row.child(format(row.data())).show();
$(tr).addClass('shown');
}
});
// Add a click event listener to the document object
document.addEventListener('click', function(event) {
// Check if the target of the event is the input field or any of its descendants
const isInput = event.target === input9 || input9.contains(event.target);

// If the target is the input field or any of its descendants, do nothing, otherwise, remove the is-invalid class
if (!isInput) {
input9.classList.remove('is-invalid');
}
}); 