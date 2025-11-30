var role = document.getElementById("myRole").textContent;
// Get the input field and search button elements
const input = document.getElementById('serial1');
const button = document.getElementById('search1');
const tableHeader = document.getElementById('table-header');
const editHeader = document.getElementById('edit-header');
const editButton = document.getElementById('edit-button');
const returnButton = document.getElementById('return-button');
const list=document.querySelectorAll('#lateE,#armingE,#disarmingE');
const list1=document.querySelectorAll('#armingE,#disarmingE');
//const saveAndCancelButtonContainer = document.getElementById("save-cancel-buttons-container");
//const inputsAndSelects = document.querySelectorAll('input[id^="p"], select[id^="p"]');
const cancelButton1 = document.querySelector("#save-cancel-buttons-container button:first-child");
const saveButton1 = document.querySelector("#save-cancel-buttons-container button:last-child");
const inputsAndSelects = document.querySelectorAll('.card-body input, .card-body select');
let initialValues={};
const checkboxes = document.querySelectorAll('#week input[type="checkbox"]');
button.setAttribute('disabled', '');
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
    input.value=serialReq;
    button.removeAttribute('disabled');
    getPartitions();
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
var hostStatus;
var partitionSearch;
/*checkbox*/
$('.sub_chk').prop('checked', false); // uncheck all sub checkboxes
$('#master').prop('checked', false); // uncheck the master checkbox
$(document).on('click', '.sub_chk:not(:disabled)', function() {
    // check if all sub checkboxes are checked
    var allChecked = $('.sub_chk:not(:disabled):checked').length == $('.sub_chk:not(:disabled)').length;
    // update master checkbox accordingly
    $('#master').prop('checked', allChecked);
});
jQuery('#master').on('click', function(e) {
    if($(this).is(':checked',true))  
    {
        $(".sub_chk:not(:disabled)").prop('checked', true);  
    }  
    else  
    {  
        $(".sub_chk:not(:disabled)").prop('checked',false);  
    }  
});    
var serial="";
function getPartitions(){
    $('#master').prop('checked', false); 
$("#datatablesSimple11").DataTable().clear().draw();
$(this).attr("disabled", "disabled");
var device={serial:$("#serial1").val()};
//console.log($("#serial1").val());
$.ajax({
    url: "/partitions-status",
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
        //console.log(datatablesSimple11);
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
        serial=$("#serial1").val();
        Swal.fire({
        title: 'Pas de partition',
        //text: 'Do you want to continue',
        icon: 'info',
        confirmButtonText: 'Ok'
        })
        }
        else {
            populateDataTable(response);
            $("#search1").removeAttr("disabled");
            serial=$("#serial1").val();
            document.getElementById("buttons").style.display = "block";
            hostStatus1(device);
            partitionSearch1(device);
            
            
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
$("#search1").click(function(){
    getPartitions();
});
function hostStatus1(device){
    $.ajax({
        mimeType: 'text/plain; charset=utf-8',
        url: "/hostStatus",
        type: "POST",
        dataType:"text",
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
        try {
        hostStatus=  JSON.parse(response);
        
        } catch (e) {}
        },
        error: function(xhr, status, error) {Swal.close();
        }
    });
}
function partitionSearch1(device){
    $.ajax({
        mimeType: 'text/plain; charset=utf-8',
        url: "/partitionSearch",
        type: "POST",
        dataType:"text",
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
        try {
        partitionSearch = JSON.parse(response);

        } catch (e) {}
        },
        error: function(xhr, status, error) {Swal.close();
        }
    });
}
var t
var partitionSimpleTable;
function populateDataTable(data) {
    $("#datatablesSimple11").DataTable().clear().draw();
    partitionSimpleTable=$('#datatablesSimple11').DataTable({
        "language": language,
        //paging: false,
        ordering: false,
        //info: false,
        scrollX: true,
        destroy: true,
        
        //searching: false,
        autoWidth: false
    });
    partitionSimpleTable.columns([8,9,10,11,12,13,14,15,16,17,18,19]).visible(false);
    var row = 1;
    
    $.each(data, function (index, value) {
    var status="";
    if(value.status=="disarm"){
        status='<span class="badge bg-info">Désarmer</span>';
    }
    else if(value.status=="stay"){
        status='<span class="badge bg-success">Armement en mode à domicile</span>';
    }
    else if(value.status=="away"){
        status='<span class="badge bg-success">Armement en mode absence</span>';
    }
    else if(value.status=="arming"){
        status='<span class="badge bg-success">Armer</span>';
    }
    else{
        status='<span class="badge bg-success">'+value.status+'</span>';
    }
    $('#datatablesSimple11').dataTable().fnAddData( [
        //row,
        /*0*/value.enabled?'<input type="checkbox" class="form-check-input sub_chk" data-id="' +value.id+ '">':'<input type="checkbox" class="form-check-input sub_chk" data-id="' +value.id+ '" disabled="disabled">',
        value.id,
        value.name,
        value.enabled?'Oui':'Non',
        status,
        value.alarm? role<3?'Alarm <a class="clear" title="Clear Alarms" data-toggle="tooltip"><i class="fa fa-ban" aria-hidden="true"></i></a>':'Alarm':'No Alarm',
        value.delay,
        value.enabled?'<a id="editpartition" class="edit" title="Modifier" data-toggle="tooltip"><i class="fa fa-pencil" aria-hidden="true"></i></a>' +
        '<a class="arm" title="Arm/Disarm" data-toggle="tooltip"><i class="fa fa-bell" aria-hidden="true"></i></a>'
        :'<a id="editpartition" class="edit" title="Modifier" data-toggle="tooltip"><i class="fa fa-pencil" aria-hidden="true"></i></a>'+
        '<a class="arm" title="Arm/Disarm" data-toggle="tooltip" style="display: none;"><i class="fa fa-bell" aria-hidden="true"></i></a>',
        /*8*/value.lateE,//0
        /*9*/value.late,//1
        /*10*/value.armingE,//2
        /*11*/value.arming,//3
        /*12*/value.disarmingE,//4
        /*13*/value.disarming,//5
        /*14*/value.weekE,//6
        /*15*/value.week,//7
        /*16*/value.holidayE,//8
        /*17*/value.holiday,//9
        /*18*/value.singleE,//10
        /*19*/value.mandatoryE//11


        
        ]);

    row++;
    });

}


// Add a click event listener to the document object
document.addEventListener('click', function(event) {
// Check if the target of the event is the input field or any of its descendants
const isInput = event.target === input || input.contains(event.target);

// If the target is the input field or any of its descendants, do nothing, otherwise, remove the is-invalid class
if (!isInput) {
input.classList.remove('is-invalid');
}
});
var tab;
var rowIndex;
$(document).on("click", "#editpartition", function(){
tab=$(this);
rowIndex = $(this).closest('tr').index();
var id=$(this).parents("tr").find('td:nth-child(2)').text();
var name=$(this).parents("tr").find('td:nth-child(3)').text();
if($(this).parents("tr").find('td:nth-child(4)').text()=="Oui") $("#enabled").prop("checked", true);
else $("#enabled").prop("checked", false);
document.getElementById('name').value =name;
document.getElementById('idpartition').value =id;

//openModal1();
//timer call
var data = partitionSimpleTable.columns([8,9,10,11,12,13,14,15,16,17,18,19]).data();
populateTimer(data);
$("#datatablesSimpleb").DataTable().clear().draw();
$("#datatablesSimplea").DataTable().clear().draw();
displayPartition(hostStatus,partitionSearch,id);
document.getElementById('partition-title').textContent =name;
document.getElementById('nav-home-tab').click();
tableHeader.style.display = 'none';
editHeader.style.display = 'block';
/*init cfg*/
inputsAndSelects.forEach(element => {
    if (element.type === "checkbox") {
      initialValues[element.id]=element.checked;
    }else{
      initialValues[element.id] = element.value;}
});
initialValues["holidaytable"]=$('.holidaytable').html();
initialValues["datatablesSimplea"]=$('#datatablesSimplea').html();
initialValues["datatablesSimpleb"]=$('#datatablesSimpleb').html();
});

// Event listener for the "Return" button
returnButton.addEventListener('click', () => {
    editHeader.style.display = 'none';
    tableHeader.style.display = 'block';
});

function openModal1() {
/*document.getElementById("backdrop1").style.display = "block"
document.getElementById("exampleModal1").style.display = "block"
document.getElementById("exampleModal1").classList.add("show");

const closeButton1 = document.querySelector('#exampleModal1 .btn-close');
const modal = new bootstrap.Modal(document.querySelector('#exampleModal1'));

closeButton1.addEventListener('click', function() {
closeModal1();
});*/
}
function closeModal1() {
document.getElementById("backdrop1").style.display = "none"
document.getElementById("exampleModal1").style.display = "none"
document.getElementById("exampleModal1").classList.remove("show");
}
$("#saveBtn1").click(function(){
saveInfo1();
});
$("#cancelBtn1").click(function(){
//closeModal1();
});
//save button
saveButton1.addEventListener("click", () => {
    saveInfo1();
});
cancelButton1.addEventListener("click", () => {
    declineChanges();
});

function saveInfo1() {
    partition={
    serial:serial,
    id:document.getElementById('idpartition').value,
    name:document.getElementById('name').value,
    enabled:document.getElementById('enabled').checked,
    lateE:document.getElementById('lateE').checked,
    armingE:document.getElementById('armingE').checked,
    disarmingE:document.getElementById('disarmingE').checked,
    weekE:document.getElementById('weekE').checked,
    holidayE:document.getElementById('holidayE').checked,
    singleE:document.getElementById('singleE').checked,
    mandatoryE:document.getElementById('mandatoryE').checked,
    late:document.getElementById('late').value,
    arming:document.getElementById('arming').value,
    disarming:document.getElementById('disarming').value,
    week:[],
    holiday:[],
    zones:[],
    keypads:[],
    cards:[],
    sirens:[],
    relays:[],
    transmitters:[],
    ipcs:[]


    }
    checkboxes.forEach((checkbox) => {
        if (checkbox.checked) {
            partition["week"].push(checkbox.id)
        } 
    });
    $('.holidaytable tbody tr').each(function () {
        const $columns = $(this).find('td'); // Find all columns in the current row
        if ($columns.length >= 2) {
            const start = $columns.eq(0).text(); // Get text from the first column
            const end = $columns.eq(1).text(); // Get text from the second column
            partition["holiday"].push({ "start":start, "end":end });
        }
    });

    $(".sub_chkzones:checked").each(function() {  
        partition.zones.push($(this).attr('data-id'));
    });
    $(".sub_chkkeypads:not(:disabled):checked").each(function() {  
        partition.keypads.push($(this).attr('data-id'));
    });
    $(".sub_chkcards:not(:disabled):checked").each(function() {  
        partition.cards.push($(this).attr('data-id'));
    });
    $(".sub_chksirens:not(:disabled):checked").each(function() {  
        partition.sirens.push($(this).attr('data-id'));
    });
    $(".sub_chkrelays:not(:disabled):checked").each(function() {  
        partition.relays.push($(this).attr('data-id'));
    });
    $(".sub_chktransmitters:not(:disabled):checked").each(function() {  
        partition.transmitters.push($(this).attr('data-id'));
    });
    $(".sub_chkipcs:not(:disabled):checked").each(function() {  
        partition.ipcs.push($(this).attr('data-id'));
    });
    console.log(partition);
    $.ajax({
    url: "/update-partition",
    type: "POST",
    dataType: "json",
    contentType: "application/json",
    data: JSON.stringify(partition),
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
        Swal.fire({
        title: 'Pas de partition',
        //text: 'Do you want to continue',
        icon: 'info',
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
            if(partition['enabled']){
                tab.parents("tr").find('td:nth-child(4)').text("Oui");
                tab.parents("tr").find('td:nth-child(1) input').prop('disabled', false);
                tab.parents("tr").find('td:nth-child(8) a.arm').show();
        
            }
            
            else{
                tab.parents("tr").find('td:nth-child(4)').text("Non");
                tab.parents("tr").find('td:nth-child(1) input').prop('disabled', true);
                tab.parents("tr").find('td:nth-child(8) a.arm').hide();
        
            }
            document.getElementById('partition-title').textContent =partition['name'];
            tab.parents("tr").find('td:nth-child(3)').text(partition['name']);
            partitionSimpleTable.cell(rowIndex,9).data(partition.late);
            partitionSimpleTable.cell(rowIndex,11).data(partition.arming);
            partitionSimpleTable.cell(rowIndex,13).data(partition.disarming);
            partitionSimpleTable.cell(rowIndex,15).data(partition.week);
            partitionSimpleTable.cell(rowIndex,17).data(partition.holiday);
            partitionSimpleTable.cell(rowIndex,8).data(partition.lateE?1:0);
            partitionSimpleTable.cell(rowIndex,10).data(partition.armingE?1:0);
            partitionSimpleTable.cell(rowIndex,12).data(partition.disarmingE?1:0);
            partitionSimpleTable.cell(rowIndex,14).data(partition.weekE?1:0);
            partitionSimpleTable.cell(rowIndex,16).data(partition.holidayE?1:0);
            partitionSimpleTable.cell(rowIndex,18).data(partition.singleE?1:0);
            partitionSimpleTable.cell(rowIndex,19).data(partition.mandatoryE?1:0);
            var device={serial:partition.serial};
            partition["suppzones"]=[];
            partition["suppsirens"]=[];
            partition["suppkeypads"]=[];
            partition["suppcards"]=[];
            partition["suppipcs"]=[];
            partition["supptransmitters"]=[];
            partition["supprelays"]=[];
            $(".sub_chkzones:not(:checked)").each(function() {  
                partition.suppzones.push($(this).attr('data-id'));
            });
            $(".sub_chkkeypads:not(:checked)").each(function() {  
                partition.suppkeypads.push($(this).attr('data-id'));
            });
            $(".sub_chkcards:not(:checked)").each(function() {  
                partition.suppcards.push($(this).attr('data-id'));
            });
            $(".sub_chksirens:not(:checked)").each(function() {  
                partition.suppsirens.push($(this).attr('data-id'));
            });
            $(".sub_chkrelays:not(:checked)").each(function() {  
                partition.supprelays.push($(this).attr('data-id'));
            });
            $(".sub_chktransmitters:not(:checked)").each(function() {  
                partition.supptransmitters.push($(this).attr('data-id'));
            });
            $(".sub_chkipcs:not(:checked)").each(function() {  
                partition.suppipcs.push($(this).attr('data-id'));
            });
            updateParams(partition,partitionSearch);
        }

    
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
    },
    complete: function () {
        // Close the modal here (assuming closeModal1 is a function to close the modal)
        closeModal1();
    }
    });

}

var cmdID;
$(document).on("click", ".arm", function(){
    tab=$(this);
    cmdID=$(this).parents("tr").find("td:nth-child(2)").text();
    if($(this).parents("tr").find("td:nth-child(5)").text()=="Désarmer"){
        document.getElementById("armstay").checked = true;
        document.getElementById("div1").style.display = "none";
        document.getElementById("div2").style.display = "block";
        document.getElementById("div3").style.display = "block";
    }
    else{
        document.getElementById("cmddisarm").checked = true;
        document.getElementById("div1").style.display = "block";
        document.getElementById("div2").style.display = "none";
        document.getElementById("div3").style.display = "none";
    }
    //document.getElementById('serial1').value=$(this).parents("tr").find("td:nth-child(2)").text();
    $('#cmdID').val('Partition '+cmdID);
    openModal();

    });
    const saveButton = document.getElementById('saveCmd'); 
    const cancelButton = document.getElementById('cancelCmd'); 
    function openModal() {
        document.getElementById("backdrop").style.display = "block"
        document.getElementById("exampleModal").style.display = "block"
        document.getElementById("exampleModal").classList.add("show");      
        const closeButton = document.querySelector('#exampleModal .btn-close');
        const modal = new bootstrap.Modal(document.querySelector('#exampleModal'));
        closeButton.addEventListener('click', function() {
        closeModal();
        });
        
        }
    function closeModal() {
        document.getElementById("backdrop").style.display = "none"
        document.getElementById("exampleModal").style.display = "none"
        document.getElementById("exampleModal").classList.remove("show");
    }
    cancelButton.addEventListener('click', function() {
        closeModal();
    });
    saveButton.addEventListener('click', function() {
        const selectedOption = document.querySelector('input[name="textEditor"]:checked').value;
        var cmd={
            serial:serial,
            cmd:selectedOption,
            id:[cmdID]
        }
        
        $.ajax({
            url: "/cmd-partition",
            type: "POST",
            dataType: "json",
            contentType: "application/json",
            data: JSON.stringify(cmd),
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
                serial=$("#serial1").val();
                Swal.fire({
                title: 'Pas de partition',
                //text: 'Do you want to continue',
                icon: 'info',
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
                    
                    var status;
                    if (response.output == "disarm") {
                        status = '<span class="badge bg-info">Désarmer</span>';
                    }
                    else if (response.output == "arming") {
                        status = '<span class="badge bg-success">Armer</span>';
                    }
                    else if (response.output == "stay") {
                        status = '<span class="badge bg-success">Armement en mode à domicile</span>';
                    } 
                    else if (response.output == "away") {
                        status = '<span class="badge bg-success">Armement en mode absence</span>';
                    }
                    else {
                        status = '<span class="badge bg-success">' + response.output + '</span>';
                    }
                    tab.parents("tr").find('td:nth-child(5)').html(status);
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
            }
            });
        closeModal();
});
$(".disarm-all").click(function(){
    var cmd={
        serial:serial,
        cmd:"disarm",
        id:[]
    };
    $(".sub_chk:not(:disabled):checked").each(function() {  
      cmd.id.push($(this).attr('data-id'));
    });
    if(cmd.id.length<2)  
    {  
        Swal.fire({
            title: 'Veuillez sélectionner au moins 2 Partitions',
            //text: 'Do you want to continue',
            icon: 'warning',
            confirmButtonText: 'Ok'
            }) 
    }  
    else {
        commande(cmd);
    }
});
$('#armStayOption').click(function() {
    var cmd={
        serial:serial,
        cmd:"stay",
        id:[]
    };
    $(".sub_chk:not(:disabled):checked").each(function() {  
      cmd.id.push($(this).attr('data-id'));
    });
    if(cmd.id.length<2)  
    {  
        Swal.fire({
            title: 'Please select at least 2 Partitions',
            //text: 'Do you want to continue',
            icon: 'warning',
            confirmButtonText: 'Ok'
            }) 
    }  
    else {
        commande(cmd);
    }
  });

  $('#armAwayOption').click(function() {
    var cmd={
        serial:serial,
        cmd:"away",
        id:[]
    };
    $(".sub_chk:not(:disabled):checked").each(function() {  
      cmd.id.push($(this).attr('data-id'));
    });
    if(cmd.id.length<2)  
    {  
        Swal.fire({
            title: 'Please select at least 2 Partitions',
            //text: 'Do you want to continue',
            icon: 'warning',
            confirmButtonText: 'Ok'
            }) 
    }  
    else {
        commande(cmd);
    }
  });
function commande(cmd){
    console.log(cmd);
    $.ajax({
        url: "/cmd-partition",
        type: "POST",
        dataType: "json",
        contentType: "application/json",
        data: JSON.stringify(cmd),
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
            serial=$("#serial1").val();
            Swal.fire({
            title: 'Pas de partition',
            //text: 'Do you want to continue',
            icon: 'info',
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
                
                var status;
                
                if (response.output == "disarm") {
                    status = '<span class="badge bg-info">Désarmer</span>';
                }
                else if (response.output == "arming") {
                    status = '<span class="badge bg-success">Armer</span>';
                }
                else if (response.output == "stay") {
                    status = '<span class="badge bg-success">Armement en mode à domicile</span>';
                } 
                else if (response.output == "away") {
                    status = '<span class="badge bg-success">Armement en mode absence</span>';
                }
                else {
                    status = '<span class="badge bg-success">' + response.output + '</span>';
                }
                $(".sub_chk:not(:disabled):checked").each(function() {  
                    $(this).closest("tr").find('td:nth-child(5)').html(status);
                });
                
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
        }
        });
}
var cmdID;
$(document).on("click", ".clear", function(){
    var device={
        serial:serial,
        id:$(this).parents("tr").find("td:nth-child(2)").text()
    }  
    Swal.fire({
    title: 'Êtes-vous sûr?',
    text: "Clear Partition Alarms",
    icon: 'warning',
    showCancelButton: true,
        cancelButtonText: 'Annuler',
    confirmButtonColor: '#3085d6',
    cancelButtonColor: '#d33',
    confirmButtonText: 'Oui'
    }).then((result) => {
    if (result.isConfirmed) {
        shouldRefreshData=false;
        $.ajax({
        url: "/clear-partition",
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
            document.getElementById('serial1').value=param["serial"];
            document.getElementById('search1').click();
            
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
function displayPartition(host,search,id){
    var matchPartition=search.MatchResults.find(result => result.SubSys.id == id);
    //console.log(matchPartition);
    if(matchPartition){
        var linkzones=matchPartition.SubSys.linkageZones;
        var supportzones=matchPartition.SubSys.supportLinkageZones;
        var linkkeypads,supportkeypads;//1
        var linkrelays,supportrelays;//2
        var linksirens,supportsirens;//3
        var linkcardReaders,supportcardReaders;//4
        var linktransmitters,supporttransmitters;//5
        var linkipcs,supportipcs;//6
        var linkoutputModules,supportoutputModules;//7
        var matchKeypads=matchPartition.SubSys.LinkageExDevList.find(result => result.linkageExDevType == "keypad");
        if(matchKeypads){
            linkkeypads=matchKeypads.linkageExDevID;
            supportkeypads=matchKeypads.supportLinkageExDevID;
        }
        var matchRelays=matchPartition.SubSys.LinkageExDevList.find(result => result.linkageExDevType == "relay");
        if(matchRelays){
            linkrelays=matchRelays.linkageExDevID;
            supportrelays=matchRelays.supportLinkageExDevID;
        }
        var matchSirens=matchPartition.SubSys.LinkageExDevList.find(result => result.linkageExDevType == "siren");
        if(matchSirens){
            linksirens=matchSirens.linkageExDevID;
            supportsirens=matchSirens.supportLinkageExDevID;
        }
        var matchCardReaders=matchPartition.SubSys.LinkageExDevList.find(result => result.linkageExDevType == "cardReader");
        if(matchCardReaders){
            linkcardReaders=matchCardReaders.linkageExDevID;
            supportcardReaders=matchCardReaders.supportLinkageExDevID;
        }   
        var matchTransmitters=matchPartition.SubSys.LinkageExDevList.find(result => result.linkageExDevType == "transmitter");
        if(matchTransmitters){
            linktransmitters=matchTransmitters.linkageExDevID;
            supporttransmitters=matchTransmitters.supportLinkageExDevID;
        }
        var matchIPCs=matchPartition.SubSys.LinkageExDevList.find(result => result.linkageExDevType == "IPC");
        if(matchIPCs){
            linkipcs=matchIPCs.linkageExDevID;
            supportipcs=matchIPCs.supportLinkageExDevID;
        }
        var matchOutputModules=matchPartition.SubSys.LinkageExDevList.find(result => result.linkageExDevType == "outputModule");
        if(matchOutputModules){
            linkoutputModules=matchOutputModules.linkageExDevID;
            supportoutputModules=matchOutputModules.supportLinkageExDevID;
        }
        
        if(linkzones.length || supportzones.length){
            
            var simpleTable=$('#datatablesSimplea').DataTable({
        "language": language,
                paging: true,
                ordering: false,
                info: false,
                searching: true,
                destroy: true,
                autoWidth: false
            });
        }
        else{
            var simpleTable=$('#datatablesSimplea').DataTable({
        "language": language,
                paging: false,
                ordering: false,
                info: false,
                searching: false,
                destroy: true,
                autoWidth: false
            });
        }
        if(linkkeypads.length || supportkeypads.length || linkrelays.length || supportrelays.length || linksirens.length || supportsirens.length ||
            linkcardReaders.length || supportcardReaders.length || linktransmitters.length || supporttransmitters.length
            || linkipcs.length || supportipcs.length || linkoutputModules.length || supportoutputModules.length){
            
            var simpleTable=$('#datatablesSimpleb').DataTable({
        "language": language,
                paging: true,
                ordering: false,
                info: false,
                searching: true,
                destroy: true,
                autoWidth: false
            });
        }
        else{
            var simpleTable=$('#datatablesSimpleb').DataTable({
        "language": language,
                paging: false,
                ordering: false,
                info: false,
                searching: false,
                destroy: true,
                autoWidth: false
            });
        }
        var status="";
        /*********** */
        for(var i=0;i<linkzones.length;i++){
            var matchZone=host.AlarmHostStatus.ZoneList.find(result => result.Zone.id == linkzones[i]);
            if(matchZone){
                if(matchZone.Zone.status=="online"){
                    status='<span class="badge bg-success">Online</span>';
                }
                else if(matchZone.Zone.status=="offline"){
                    status='<span class="badge bg-danger">Offline</span>';
                }
                else{
                    status='<span class="badge bg-warning text-dark">'+matchZone.Zone.status+'</span>'
                }
            $('#datatablesSimplea').dataTable().fnAddData( [
                //row,
                matchZone.Zone.status=="online"?'<div class="form-check"><input type="checkbox" class="form-check-input  sub_chk1  sub_chkzones" data-id="' + matchZone.Zone.id + '" checked></div>':
                '<div class="form-check"><input type="checkbox" class="form-check-input  sub_chk1  sub_chkzones" data-id="' + matchZone.Zone.id + '" checked disabled></div>',
                matchZone.Zone.id,
                matchZone.Zone.name,
                status,
                matchZone.Zone.detectorType
                
            ]);
            }
        }
        for(var i=0;i<supportzones.length;i++){
            var matchZone=host.AlarmHostStatus.ZoneList.find(result => result.Zone.id == supportzones[i]);
            if(matchZone){
                if(matchZone.Zone.status=="online"){
                    status='<span class="badge bg-success">Online</span>';
                }
                else if(matchZone.Zone.status=="offline"){
                    status='<span class="badge bg-danger">Offline</span>';
                }
                else{
                    status='<span class="badge bg-warning text-dark">'+matchZone.Zone.status+'</span>'
                }
            $('#datatablesSimplea').dataTable().fnAddData( [
                //row,
                matchZone.Zone.status=="online"?'<div class="form-check"><input type="checkbox" class="form-check-input  sub_chk1  sub_chkzones" data-id="' + matchZone.Zone.id + '"></div>':
                '<div class="form-check"><input type="checkbox" class="form-check-input  sub_chk1  sub_chkzones" data-id="' + matchZone.Zone.id + '" disabled></div>',
                matchZone.Zone.id,
                matchZone.Zone.name,
                status,
                matchZone.Zone.detectorType
                
            ]);
            }
        }
       ///////////////////
        for(var i=0;i<linkkeypads.length;i++){
            var matchZone=host.AlarmHostStatus.ExDevStatus.KeypadList.find(result => result.Keypad.id == linkkeypads[i]);
            if(matchZone){
                if(matchZone.Keypad.status=="online"){
                    status='<span class="badge bg-success">Online</span>';
                }
                else if(matchZone.Keypad.status=="offline"){
                    status='<span class="badge bg-danger">Offline</span>';
                }
                else{
                    status='<span class="badge bg-warning text-dark">'+matchZone.Keypad.status+'</span>'
                }
            $('#datatablesSimpleb').dataTable().fnAddData( [
                //row,
                '<div class="form-check"><input type="checkbox" class="form-check-input  sub_chk2  sub_chkkeypads" data-id="' + matchZone.Keypad.id + '" checked></div>',
                matchZone.Keypad.id,
                matchZone.Keypad.name,
                status,
                "Clavier"
                
            ]);
            }
        }
        for(var i=0;i<supportkeypads.length;i++){
            var matchZone=host.AlarmHostStatus.ExDevStatus.KeypadList.find(result => result.Keypad.id == supportkeypads[i]);
            if(matchZone){
                if(matchZone.Keypad.status=="online"){
                    status='<span class="badge bg-success">Online</span>';
                }
                else if(matchZone.Keypad.status=="offline"){
                    status='<span class="badge bg-danger">Offline</span>';
                }
                else{
                    status='<span class="badge bg-warning text-dark">'+matchZone.Keypad.status+'</span>'
                }
            $('#datatablesSimpleb').dataTable().fnAddData( [
                //row,
                '<div class="form-check"><input type="checkbox" class="form-check-input  sub_chk2  sub_chkkeypads" data-id="' + matchZone.Keypad.id + '"></div>',
                matchZone.Keypad.id,
                matchZone.Keypad.name,
                status,
                "Clavier"
                
            ]);
            }
        }
       ///////////////////
        for(var i=0;i<linkcardReaders.length;i++){
            var matchZone=host.AlarmHostStatus.ExDevStatus.CardReaderList.find(result => result.CardReader.id == linkcardReaders[i]);
            if(matchZone){
                if(matchZone.CardReader.status=="online"){
                    status='<span class="badge bg-success">Online</span>';
                }
                else if(matchZone.CardReader.status=="offline"){
                    status='<span class="badge bg-danger">Offline</span>';
                }
                else{
                    status='<span class="badge bg-warning text-dark">'+matchZone.CardReader.status+'</span>'
                }
            $('#datatablesSimpleb').dataTable().fnAddData( [
                //row,
                '<div class="form-check"><input type="checkbox" class="form-check-input  sub_chk2  sub_chkcards" data-id="' + matchZone.CardReader.id + '" checked></div>',
                matchZone.CardReader.id,
                matchZone.CardReader.name,
                status,
                "Lecteur de tag"
                
            ]);
            }
        }
        for(var i=0;i<supportcardReaders.length;i++){
            var matchZone=host.AlarmHostStatus.ExDevStatus.CardReaderList.find(result => result.CardReader.id == supportcardReaders[i]);
            if(matchZone){
                if(matchZone.CardReader.status=="online"){
                    status='<span class="badge bg-success">Online</span>';
                }
                else if(matchZone.CardReader.status=="offline"){
                    status='<span class="badge bg-danger">Offline</span>';
                }
                else{
                    status='<span class="badge bg-warning text-dark">'+matchZone.CardReader.status+'</span>'
                }
            $('#datatablesSimpleb').dataTable().fnAddData( [
                //row,
                '<div class="form-check"><input type="checkbox" class="form-check-input  sub_chk2  sub_chkcards" data-id="' + matchZone.CardReader.id + '"></div>',
                matchZone.CardReader.id,
                matchZone.CardReader.name,
                status,
                "Lecteur de tag"
                
            ]);
            }
        }
       ///////////////////
        for(var i=0;i<linksirens.length;i++){
            var matchZone=host.AlarmHostStatus.ExDevStatus.SirenList.find(result => result.Siren.id == linksirens[i]);
            if(matchZone){
                if(matchZone.Siren.status=="on"){
                    status='<span class="badge bg-success">ON</span>';
                }
                else if(matchZone.Siren.status=="off"){
                    status='<span class="badge bg-danger">OFF</span>';
                }
                else{
                    status='<span class="badge bg-warning text-dark">'+matchZone.Siren.status+'</span>'
                }
            $('#datatablesSimpleb').dataTable().fnAddData( [
                //row,
                '<div class="form-check"><input type="checkbox" class="form-check-input  sub_chk2  sub_chksirens" data-id="' + matchZone.Siren.id + '" checked></div>',
                matchZone.Siren.id,
                matchZone.Siren.name,
                status,
                "Sirène"
                
            ]);
            }
        }
        for(var i=0;i<supportsirens.length;i++){
            var matchZone=host.AlarmHostStatus.ExDevStatus.SirenList.find(result => result.Siren.id == supportsirens[i]);
            if(matchZone){
                if(matchZone.Siren.status=="on"){
                    status='<span class="badge bg-success">ON</span>';
                }
                else if(matchZone.Siren.status=="off"){
                    status='<span class="badge bg-danger">OFF</span>';
                }
                else{
                    status='<span class="badge bg-warning text-dark">'+matchZone.Siren.status+'</span>'
                }
            $('#datatablesSimpleb').dataTable().fnAddData( [
                //row,
                '<div class="form-check"><input type="checkbox" class="form-check-input  sub_chk2  sub_chksirens" data-id="' + matchZone.Siren.id + '"></div>',
                matchZone.Siren.id,
                matchZone.Siren.name,
                status,
                "Sirène"
                
            ]);
            }
        }
       ///////////////////
        for(var i=0;i<linkrelays.length;i++){
            var matchZone=host.AlarmHostStatus.ExDevStatus.OutputList.find(result => result.Output.id == linkrelays[i]);
            if(matchZone){
                if(matchZone.Output.status=="on"){
                    status='<span class="badge bg-success">ON</span>';
                }
                else if(matchZone.Output.status=="off"){
                    status='<span class="badge bg-danger">OFF</span>';
                }
                else{
                    status='<span class="badge bg-warning text-dark">'+matchZone.Output.status+'</span>'
                }
            $('#datatablesSimpleb').dataTable().fnAddData( [
                //row,
                '<div class="form-check"><input type="checkbox" class="form-check-input  sub_chk2  sub_chkrelays" data-id="' + matchZone.Output.id + '" checked></div>',
                matchZone.Output.id,
                matchZone.Output.name,
                status,
                "Automatique"
                
            ]);
            }
        }
        for(var i=0;i<supportrelays.length;i++){
       
            var matchZone=host.AlarmHostStatus.ExDevStatus.OutputList.find(result => result.Output.id == supportrelays[i]);
            if(matchZone){
                if(matchZone.Output.status=="on"){
                    status='<span class="badge bg-success">ON</span>';
                }
                else if(matchZone.Output.status=="off"){
                    status='<span class="badge bg-danger">OFF</span>';
                }
                else{
                    status='<span class="badge bg-warning text-dark">'+matchZone.Output.status+'</span>'
                }
            $('#datatablesSimpleb').dataTable().fnAddData( [
                //row,
                '<div class="form-check"><input type="checkbox" class="form-check-input  sub_chk2  sub_chkrelays" data-id="' + matchZone.Output.id + '"></div>',
                matchZone.Output.id,
                matchZone.Output.name,
                status,
                "Automatique"
                
            ]);
            }
        }
       ///////////////////
        for(var i=0;i<linktransmitters.length;i++){
            var matchZone=host.AlarmHostStatus.ExDevStatus.TransmitterList.find(result => result.Transmitter.id == linktransmitters[i]);
            if(matchZone){
                if(matchZone.Transmitter.status=="on"){
                    status='<span class="badge bg-success">Online</span>';
                }
                else if(matchZone.Transmitter.status=="offline"){
                    status='<span class="badge bg-danger">Offline</span>';
                }
                else{
                    status='<span class="badge bg-warning text-dark">'+matchZone.Transmitter.status+'</span>'
                }
            $('#datatablesSimpleb').dataTable().fnAddData( [
                //row,
                '<div class="form-check"><input type="checkbox" class="form-check-input  sub_chk2  sub_chktransmitters" data-id="' + matchZone.Transmitter.id + '" checked></div>',
                matchZone.Transmitter.id,
                matchZone.Transmitter.name,
                status,
                "Transmitter"
                
            ]);
            }
        }
        for(var i=0;i<supporttransmitters.length;i++){
            var matchZone=host.AlarmHostStatus.ExDevStatus.TransmitterList.find(result => result.Transmitter.id == supporttransmitters[i]);
            if(matchZone){
                if(matchZone.Transmitter.status=="on"){
                    status='<span class="badge bg-success">Online</span>';
                }
                else if(matchZone.Transmitter.status=="offline"){
                    status='<span class="badge bg-danger">Offline</span>';
                }
                else{
                    status='<span class="badge bg-warning text-dark">'+matchZone.Transmitter.status+'</span>'
                }
            $('#datatablesSimpleb').dataTable().fnAddData( [
                //row,
                '<div class="form-check"><input type="checkbox" class="form-check-input  sub_chk2  sub_chktransmitters" data-id="' + matchZone.Transmitter.id + '"></div>',
                matchZone.Transmitter.id,
                matchZone.Transmitter.name,
                status,
                "Transmitter"
                
            ]);
            }
        }
       ///////////////////
        for(var i=0;i<linkipcs.length;i++){
            var matchZone=host.AlarmHostStatus.IPCZoneList.find(result => result.channelID == linkipcs[i]);
            if(matchZone){
                if(matchZone.chanDetectResult=="connect"){
                    status='<span class="badge bg-success">connect</span>';
                }
                else {
                    status='<span class="badge bg-danger">'+matchZone.chanDetectResult+'</span>';
                }
                
            $('#datatablesSimpleb').dataTable().fnAddData( [
                //row,
                '<div class="form-check"><input type="checkbox" class="form-check-input  sub_chk2  sub_chkipcs" data-id="' + matchZone.channelID + '" checked></div>',
                matchZone.channelID,
                matchZone.name,
                status,
                "Caméra réseau"
                
            ]);
            }
        }
        for(var i=0;i<supportipcs.length;i++){
            console.log(supportipcs);
            var matchZone=host.AlarmHostStatus.IPCZoneList.find(result => result.channelID == supportipcs[i]);
            if(matchZone){
                if(matchZone.chanDetectResult=="connect"){
                    status='<span class="badge bg-success">connect</span>';
                }
                else {
                    status='<span class="badge bg-danger">'+matchZone.chanDetectResult+'</span>';
                }
                
            $('#datatablesSimpleb').dataTable().fnAddData( [
                //row,
                '<div class="form-check"><input type="checkbox" class="form-check-input  sub_chk2  sub_chkipcs" data-id="' + matchZone.channelID+ '"></div>',
                matchZone.channelID,
                matchZone.name,
                status,
                "Caméra réseau"
                
            ]);
            }
        }
       ///////////////////
    }
    var allChecked = $('.sub_chk1:checked:not(:disabled)').length == $('.sub_chk1:not(:disabled)').length;
    // update master checkbox accordingly
    $('#master1').prop('checked', allChecked);
    allChecked = $('.sub_chk2:checked:not(:disabled)').length == $('.sub_chk2:not(:disabled)').length;
    // update master checkbox accordingly
    $('#master2').prop('checked', allChecked);
}
function updateParams(partition,search){
    var matchPartition=search.MatchResults.find(result => result.SubSys.id == partition.id);
    if(matchPartition){
        matchPartition.SubSys.linkageZones=partition.zones;
        matchPartition.SubSys.supportLinkageZones=partition.suppzones;
        var matchKeypads=matchPartition.SubSys.LinkageExDevList.find(result => result.linkageExDevType == "keypad");
        if(matchKeypads){
            matchKeypads.linkageExDevID=partition.keypads;
            matchKeypads.supportLinkageExDevID=partition.suppkeypads;
        }
        var matchRelays=matchPartition.SubSys.LinkageExDevList.find(result => result.linkageExDevType == "relay");
        if(matchRelays){
            matchRelays.linkageExDevID=partition.relays;
            matchRelays.supportLinkageExDevID=partition.supprelays;
        }
        var matchSirens=matchPartition.SubSys.LinkageExDevList.find(result => result.linkageExDevType == "siren");
        if(matchSirens){
            matchSirens.linkageExDevID=partition.sirens;
            matchSirens.supportLinkageExDevID=partition.suppsirens;
        }
        var matchCardReaders=matchPartition.SubSys.LinkageExDevList.find(result => result.linkageExDevType == "cardReader");
        if(matchCardReaders){
            matchCardReaders.linkageExDevID=partition.cards;
            matchCardReaders.supportLinkageExDevID=partition.suppcards;
        }   
        var matchTransmitters=matchPartition.SubSys.LinkageExDevList.find(result => result.linkageExDevType == "transmitter");
        if(matchTransmitters){
            matchTransmitters.linkageExDevID=partition.transmitters;
            matchTransmitters.supportLinkageExDevID=partition.supptransmitters;
        }
        var matchIPCs=matchPartition.SubSys.LinkageExDevList.find(result => result.linkageExDevType == "IPC");
        if(matchIPCs){
            matchIPCs.linkageExDevID=partition.ipcs;
            matchIPCs.supportLinkageExDevID=partition.suppipcs;
        }
        console.log(matchPartition.SubSy);
    }
}
////timer
const options = {
    localization: {
      locale: 'fr',
      format: 'HH:mm',
    },
    display: {
      viewMode: 'clock',
      components: {
        decades: false,
        year: false,
        month: false,
        date: false,
        hours: true,
        minutes: true,
        seconds: false,
      },
    },
    multipleDates: false,
};
const options1 = {
    localization: {
      locale: 'fr',
      format: 'MM-DD',
    },
    display: {
      viewMode: 'calendar',
      components: {
        decades: false,
        year: false,
        month: true,
        date: true,
        hours: false,
        minutes: false,
        seconds: false,
      },
    },
    multipleDates: false,
  };
const td = new tempusDominus.TempusDominus(document.getElementById('late'),options);
const td1 = new tempusDominus.TempusDominus(document.getElementById('arming'),options);
const td2 = new tempusDominus.TempusDominus(document.getElementById('disarming'),options);
var liElements = document.querySelectorAll('.common');
var liElements1 = document.querySelectorAll('.common1');
var arming= document.querySelectorAll('#armingE');


list.forEach(function(item) {
    item.addEventListener('change', function() {
    if(item.checked){
      document.getElementById("t"+item.id).classList.remove("d-none");
    }
    else{
      document.getElementById("t"+item.id).classList.add("d-none");
    }
  });
});
list1.forEach(function(item) {
    item.addEventListener('change', function() {
    if(document.getElementById('armingE').checked || document.getElementById('disarmingE').checked){
        for (var i = 0; i < liElements.length; i++) {
            var li = liElements[i];
            li.classList.remove("d-none");
        }
    }
    else{
        for (var i = 0; i < liElements.length; i++) {
            var li = liElements[i];
            li.classList.add("d-none");
        }
    }
    });
});
arming.forEach(function(item) {
    item.addEventListener('change', function() {
    if(item.checked ){
        for (var i = 0; i < liElements1.length; i++) {
            var li = liElements1[i];
            li.classList.remove("d-none");
        }
    }
    else{
        for (var i = 0; i < liElements1.length; i++) {
            var li = liElements1[i];
            li.classList.add("d-none");
        }
    }
  });
});
function populateTimer(data){
   /*if(data.locateE == 1) {
    $("#lateE").prop("checked", true);
    } else {
    $("#lateE").prop("checked", false);
    }
    if(data.armingE == 1) {
    $("#armingE").prop("checked", true);
    } else {
    $("#armingE").prop("checked", false);
    }
    if(data.disarmingE == 1) {
    $("#disarmingE").prop("checked", true);
    } else {
    $("#disarmingE").prop("checked", false);
    }
    if(data.mandatoryE == 1) {
    $("#mandatoryE").prop("checked", true);
    } else {
    $("#mandatoryE").prop("checked", false);
    }
    if(data.singleE == 1) {
    $("#singleE").prop("checked", true);
    } else {
    $("#singleE").prop("checked", false);
    }
    if(data.weekE == 1) {
    $("#weekE").prop("checked", true);
    } else {
    $("#weekE").prop("checked", false);
    }
    if(data.holidayE == 1) {
    $("#holidayE").prop("checked", true);
    } else {
    $("#holidayE").prop("checked", false);
    }
    var DateTimeVal = moment(data.late, 'HH:mm').toDate();
    td.dates.setValue(tempusDominus.DateTime.convert(DateTimeVal));
    DateTimeVal = moment(data.arming, 'HH:mm').toDate();
    td1.dates.setValue(tempusDominus.DateTime.convert(DateTimeVal));
    DateTimeVal = moment(data.disarming, 'HH:mm').toDate();
    td2.dates.setValue(tempusDominus.DateTime.convert(DateTimeVal));
    checkboxes.forEach((checkbox) => {
        if (data.week.includes(checkbox.value)) {
            checkbox.checked = true;
        } else {
            checkbox.checked = false;
        }
    });*/
    if(data[0][rowIndex] == 1) {
    $("#lateE").prop("checked", true);
    } else {
    $("#lateE").prop("checked", false);
    }
    if(data[2][rowIndex] == 1) {
    $("#armingE").prop("checked", true);
    } else {
    $("#armingE").prop("checked", false);
    }
    if(data[4][rowIndex] == 1) {
    $("#disarmingE").prop("checked", true);
    } else {
    $("#disarmingE").prop("checked", false);
    }
    if(data[11][rowIndex] == 1) {
    $("#mandatoryE").prop("checked", true);
    } else {
    $("#mandatoryE").prop("checked", false);
    }
    if(data[10][rowIndex] == 1) {
    $("#singleE").prop("checked", true);
    } else {
    $("#singleE").prop("checked", false);
    }
    if(data[6][rowIndex] == 1) {
    $("#weekE").prop("checked", true);
    } else {
    $("#weekE").prop("checked", false);
    }
    if(data[8][rowIndex] == 1) {
    $("#holidayE").prop("checked", true);
    } else {
    $("#holidayE").prop("checked", false);
    }
    var DateTimeVal = moment(data[1][rowIndex], 'HH:mm').toDate();
    td.dates.setValue(tempusDominus.DateTime.convert(DateTimeVal));
    DateTimeVal = moment(data[3][rowIndex], 'HH:mm').toDate();
    td1.dates.setValue(tempusDominus.DateTime.convert(DateTimeVal));
    DateTimeVal = moment(data[5][rowIndex], 'HH:mm').toDate();
    td2.dates.setValue(tempusDominus.DateTime.convert(DateTimeVal));
    checkboxes.forEach((checkbox) => {
        if (data[7][rowIndex].includes(checkbox.value)) {
            checkbox.checked = true;
        } else {
            checkbox.checked = false;
        }
    });
    $(".holidaytable tbody").empty();
    var op='<a id="addHoliday1" class="level2Element add"  data-toggle="tooltip"><i class="material-icons">&#xE03B;</i></a>\
    <a id="editHoliday" class="level2Element edit" data-toggle="tooltip"><i class="material-icons">&#xE254;</i></a>\
    <a id="deleteHoliday" class="level2Element delete"  data-toggle="tooltip"><i class="material-icons">&#xE872;</i></a>';
    $.each(data[9][rowIndex], function (index, value) {
        var row = '<tr>' +
        '<td>'+value.start+'</td>' +
        '<td>'+value.end+'</td>' +
        '<td>' + op + '</td>' +
        '</tr>';
        $(".holidaytable tbody").append(row);
    });
    if(role==3){
    //hide 
    var level2Element = document.querySelectorAll(".level2Element");
    for (var i = 0; i < level2Element.length; i++) {
        level2Element[i].style.display = "none";
    }
    }
    /** */
    list.forEach(function(item) {
        if(item.checked){
          document.getElementById("t"+item.id).classList.remove("d-none");
        }
        else{
          document.getElementById("t"+item.id).classList.add("d-none");
        }
    });
    if(document.getElementById('armingE').checked || document.getElementById('disarmingE').checked){
        for (var i = 0; i < liElements.length; i++) {
            var li = liElements[i];
            li.classList.remove("d-none");
        }
    }
    else{
        for (var i = 0; i < liElements.length; i++) {
            var li = liElements[i];
            li.classList.add("d-none");
        }
    }
    arming.forEach(function(item) {
    if(item.checked ){
        for (var i = 0; i < liElements1.length; i++) {
            var li = liElements1[i];
            li.classList.remove("d-none");
        }
    }
    else{
        for (var i = 0; i < liElements1.length; i++) {
            var li = liElements1[i];
            li.classList.add("d-none");
        }
    }
    });
    
    /*** */
}
function partitionTimer(){
    partition={
        serial:serial,
        id:document.getElementById('idpartition').value,
    }

    $.ajax({
    url: "/partition-param",
    type: "POST",
    dataType: "json",
    contentType: "application/json",
    data: JSON.stringify(partition),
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
        if(response.status==2){
            populateTimer(response)
        }

    
    // Handle the parsed JSON data
    } catch (e) {
    // Handle the case where the response body contains invalid JSON data
    console.error("Error parsing JSON response:", e);
    }
    },
    error: function(xhr, status, error) {Swal.close();
    // Handle error response from server
    if(xhr.status === 400){
    //alert("Bad Request: Please check the input parameters.");
    } else if(xhr.status === 500){
    //alert("Internal Server Error: Please try again later.");
    } else {
    alert("Error: " + error);
    }
    },
    complete: function () {
        openModal1();
    }
    });
}
function declineChanges(){
    // set values to initial values
    inputsAndSelects.forEach(element => {
        if (element.type === "checkbox") {
        element.checked=initialValues[element.id];
        }else{
        element.value = initialValues[element.id];}
        $('.holidaytable').html(initialValues["holidaytable"]);
        $('#datatablesSimpleb').html(initialValues["datatablesSimpleb"]);
        $('#datatablesSimplea').html(initialValues["datatablesSimpleb"]);
   });
   /** */
   list.forEach(function(item) {
    if(item.checked){
      document.getElementById("t"+item.id).classList.remove("d-none");
    }
    else{
      document.getElementById("t"+item.id).classList.add("d-none");
    }
    });
    if(document.getElementById('armingE').checked || document.getElementById('disarmingE').checked){
        for (var i = 0; i < liElements.length; i++) {
            var li = liElements[i];
            li.classList.remove("d-none");
        }
    }
    else{
        for (var i = 0; i < liElements.length; i++) {
            var li = liElements[i];
            li.classList.add("d-none");
        }
    }
    arming.forEach(function(item) {
    if(item.checked ){
        for (var i = 0; i < liElements1.length; i++) {
            var li = liElements1[i];
            li.classList.remove("d-none");
        }
    }
    else{
        for (var i = 0; i < liElements1.length; i++) {
            var li = liElements1[i];
            li.classList.add("d-none");
        }
    }
    });
    inputsAndSelects.forEach(element => {
        if (element.type === "checkbox") {
        initialValues[element.id]=element.checked;
        }else{
        initialValues[element.id] = element.value;}
    });
    /*** */
}
$('[data-toggle="tooltip"]').tooltip();
var actions = '<a id="addHoliday1" class="add"  data-toggle="tooltip"><i class="material-icons">&#xE03B;</i></a>\
<a id="editHoliday" class="edit" data-toggle="tooltip"><i class="material-icons">&#xE254;</i></a>\
<a id="deleteHoliday" class="delete"  data-toggle="tooltip"><i class="material-icons">&#xE872;</i></a>';
// Append table with add row form on add new button click

$("#addHoliday").click(function(){
$(this).attr("disabled", "disabled");
saveButton1.disabled=true;
var index = $(".holidaytable tbody tr:last-child").index();
var row = '<tr>' +
'<td><input type="text" class="holidaydate form-control"></td>' +
'<td><input type="text" class="holidaydate form-control"></td>' +
'<td>' + actions + '</td>' +
'</tr>';
$(".holidaytable").append(row);
$(".holidaytable tbody tr").eq(index + 1).find(".add, .edit").toggle();
$('[data-toggle="tooltip"]').tooltip();
const timePickerCells = document.querySelectorAll('.holidaydate');
timePickerCells.forEach((cell) => {
    const td=new tempusDominus.TempusDominus(cell, options1);
    td.dates.formatInput = function(date) { {return moment(date).format('MM-DD') } }
});

});
// Add row on add button click
$(document).on("click", "#addHoliday1", function(){
var empty = false;
var input = $(this).parents("tr").find('input[type="text"]');
input.each(function(){
if(!$(this).val()){
$(this).addClass("error");
empty = true;
} else{
$(this).removeClass("error");
}
});
var debutInput = $(this).parents("tr").find('.holidaydate:first');
var finInput = $(this).parents("tr").find('.holidaydate:last');
var debutDate = new Date(2023,debutInput.val().split('-')[0]-1,debutInput.val().split('-')[1]);
var finDate = new Date(2023,finInput.val().split('-')[0]-1,finInput.val().split('-')[1]);

if (debutDate > finDate) {
    debutInput.addClass("error");
empty = true;
} else{
    debutInput.removeClass("error");
}
$(this).parents("tr").find(".error").first().focus();
if(!empty){
input.each(function(){
$(this).parent("td").html($(this).val());
});
$(this).parents("tr").find(".add, .edit").toggle();
$("#addHoliday").removeAttr("disabled");
saveButton1.disabled=false;
}
});
// Edit row on edit button click
$(document).on("click", "#editHoliday", function(){
$(this).parents("tr").find("td:not(:last-child)").each(function(){
    $(this).html('<input type="text" class="holidaydate form-control" value="' + $(this).text() + '">');

});
$(this).parents("tr").find(".add, .edit").toggle();
$("#addHoliday").attr("disabled", "disabled");
saveButton1.disabled=true;
const timePickerCells = document.querySelectorAll('.holidaydate');
timePickerCells.forEach((cell) => {
    var d1=cell.value;
    const td=new tempusDominus.TempusDominus(cell, options1);
    td.dates.formatInput = function(date) { {return moment(date).format('MM-DD') } }
    var DateTimeVal = moment(d1, 'MM-DD').toDate();
    td.dates.setValue(tempusDominus.DateTime.convert(DateTimeVal));

});
});
// Delete row on delete button click
$(document).on("click", "#deleteHoliday", function(){
$(this).parents("tr").remove();
$("#addHoliday").removeAttr("disabled");
saveButton1.disabled=false;
});
///////////////check box
$(document).on('click', '.sub_chk1', function() {
    // check if all sub checkboxes are checked
    var allChecked = $('.sub_chk1:checked:not(:disabled)').length == $('.sub_chk1:not(:disabled)').length;
    // update master checkbox accordingly
    $('#master1').prop('checked', allChecked);
});
jQuery('#master1').on('click', function(e) {
if($(this).is(':checked',true))  
{
    $(".sub_chk1:not(:disabled)").prop('checked', true);  
}  
else  
{  
    $(".sub_chk1:not(:disabled)").prop('checked',false);  
}  
});
////
///////////////check box
$(document).on('click', '.sub_chk2', function() {
    // check if all sub checkboxes are checked
    var allChecked = $('.sub_chk2:checked:not(:disabled)').length == $('.sub_chk2:not(:disabled)').length;
    // update master checkbox accordingly
    $('#master2').prop('checked', allChecked);
});
jQuery('#master2').on('click', function(e) {
if($(this).is(':checked',true))  
{
    $(".sub_chk2:not(:disabled)").prop('checked', true);  
}  
else  
{  
    $(".sub_chk2:not(:disabled)").prop('checked',false);  
}  
});