////
// Get the input field and search button elements
const input1 = document.getElementById('serial2');
const button1 = document.getElementById('search2');
const enabled= document.getElementById('enabled');
const time= document.getElementById('p6');
const redirect= document.getElementById('p2');
const type= document.getElementById('p8');
const inputsAndSelects = document.querySelectorAll('input[id^="p"], select[id^="p"]');
// Add an input event listener to the input field
button1.setAttribute('disabled', '');
input1.addEventListener('input', function(event) {
  // Check if the value matches the specified pattern
  const isValid = event.target.validity.valid;

  // Toggle the invalid feedback and button disabled state
  if (isValid) {
    input1.classList.remove('is-invalid');
    button1.removeAttribute('disabled');
  } else {
    input1.classList.add('is-invalid');
    button1.setAttribute('disabled', '');
  }
});
// Add a click event listener to the document object
document.addEventListener('click', function(event) {
    // Check if the target of the event is the input field or any of its descendants
    const isInput = event.target === input1 || input1.contains(event.target);
  
    // If the target is the input field or any of its descendants, do nothing, otherwise, remove the is-invalid class
    if (!isInput) {
      input1.classList.remove('is-invalid');
    }
});
/****************** */
//Hik connect
var serial1="";
$("#search2").click(function(){
    $("#datatablesSimple1").DataTable().clear().draw();
    $(this).attr("disabled", "disabled");
    var device={serial:$("#serial2").val()};
    $.ajax({
    url: "/hik-connect",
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
            populateDataTable1(response);
            $("#search2").removeAttr("disabled");
            serial1=$("#serial2").val();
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

    $("#search2").removeAttr("disabled");
});
function populateDataTable1(data) {
    
    $("#datatablesSimple1").DataTable().clear().draw();
    $('#datatablesSimple1').DataTable({
        "language": language,
        paging: false,
        ordering: false,
        info: false,
        searching: false,
        scrollX: true,
        destroy: true
      });
    var row = 1;
    var data1 = [];
    data1.push(data);
    $.each(data1, function (index, value) {
        var statusBadge = (value.status1== 1) ? 
        '<span class="badge bg-success">Online</span>' : 
        '<span class="badge bg-danger">Offline</span>';
        var net="";
        if(value.net==2) net="Wired network priority";
        else if(value.net==3) net="Réseau filaire et Wi-Fi";
        else if (value.net==4) net="Réseau de données cellulaires";
        else if (value.net==1) net="Auto";
        else net="null";
    $('#datatablesSimple1').dataTable().fnAddData( [
        //row,
        value.enabled?"Oui":"Non",
        statusBadge,
        value.redirect?"Oui":"Non",
        value.type,
        value.ip,
        value.hostname,
        value.code,
        value.test?"Oui":"Non",
        value.time,
        net,
        "<a class='edit1' title='Modifier' data-toggle='tooltip'><i class='material-icons'>&#xE254;</i></a>"

        ]);

    row++;
    });
}
///enabled switch
function switchValues(){
    if(enabled.checked){
        inputsAndSelects.forEach(element=>{
            element.disabled = false;
        });
        if(redirect.checked){
            document.getElementById("p3").disabled = false;
            document.getElementById("p8").disabled = false;
    
        }
        else{
            document.getElementById("p3").disabled =true;
            document.getElementById("p8").disabled =true;
        }
        if(time.checked){
            document.getElementById("tp7").classList.remove("d-none");
        }
        else{
            document.getElementById("tp7").classList.add("d-none");
        }
        }
        else{
        inputsAndSelects.forEach(element=>{
            element.disabled =true;
        });
    }
}
enabled.addEventListener('change', function() {
    /*if(this.checked){
      inputsAndSelects.forEach(element=>{
        element.disabled = false;
        if(redirect.checked){
            document.getElementById("p3").disabled = false;
            document.getElementById("p8").disabled = false;
    
        }
        else{
            document.getElementById("p3").disabled =true;
            document.getElementById("p8").disabled =true;
        }
      });
    }
    else{
      inputsAndSelects.forEach(element=>{
        element.disabled =true;
      });
    }*/
    switchValues();
    
});
redirect.addEventListener('change', function() {
    if(this.checked){
        document.getElementById("p3").disabled = false;
        document.getElementById("p8").disabled = false;
    }
    else{

        document.getElementById("p3").disabled =true;
        document.getElementById("p8").disabled =true;
    }
});
//peiodic time swith
time.addEventListener('change', function() {
    if(time.checked){
      document.getElementById("tp7").classList.remove("d-none");
    }
    else{
      document.getElementById("tp7").classList.add("d-none");
    }
});

$(document).on("click", ".edit1", function(){
    tab=$(this);
    if($(this).parents("tr").find('td:nth-child(1)').text()=="Oui") $("#enabled").prop("checked", true);
    else $("#enabled").prop("checked", false);
    if($(this).parents("tr").find('td:nth-child(3)').text()=="Oui") $("#p2").prop("checked", true);
    else $("#p2").prop("checked", false);
    if($(this).parents("tr").find('td:nth-child(8)').text()=="Oui") $("#p6").prop("checked", true);
    else $("#p6").prop("checked", false);
    if($(this).parents("tr").find('td:nth-child(4)').text()=="hostname"){
        document.getElementById('p3').value =$(this).parents("tr").find('td:nth-child(6)').text();
        document.getElementById('p8').value = "hostname";
    }
        
    else{
        document.getElementById('p8').value = "ipaddress";
        document.getElementById('p3').value =$(this).parents("tr").find('td:nth-child(5)').text();
    }
        

    if($(this).parents("tr").find('td:nth-child(10)').text()=="Wired network priority")
    document.getElementById('p4').value = 2;
    else if($(this).parents("tr").find('td:nth-child(10)').text()=="Réseau filaire et Wi-Fi")
    document.getElementById('p4').value = 3;
    else if($(this).parents("tr").find('td:nth-child(10)').text()=="Réseau de données cellulaires")
    document.getElementById('p4').value = 4;
    else if($(this).parents("tr").find('td:nth-child(10)').text()=="Auto")
    document.getElementById('p4').value = 1;    
    document.getElementById('p5').value = $(this).parents("tr").find('td:nth-child(7)').text();
    document.getElementById('p7').value = $(this).parents("tr").find('td:nth-child(9)').text();  
    /*if(enabled.checked){
    inputsAndSelects.forEach(element=>{
        element.disabled = false;
    });
    }
    else{
    inputsAndSelects.forEach(element=>{
        element.disabled =true;
    });
    }
    if(time.checked){
    document.getElementById("tp7").classList.remove("d-none");
    }
    else{
    document.getElementById("tp7").classList.add("d-none");
    }
    if(redirect.checked){
        document.getElementById("p3").disabled = false;

    }
    else{
        document.getElementById("p3").disabled =true;
    }*/
    switchValues();
    
    openModal1();
});
function openModal1() {
    document.getElementById("backdrop1").style.display = "block"
    document.getElementById("exampleModal1").style.display = "block"
    document.getElementById("exampleModal1").classList.add("show");

    const closeButton1 = document.querySelector('#exampleModal1 .btn-close');
    const modal = new bootstrap.Modal(document.querySelector('#exampleModal1'));
    
    closeButton1.addEventListener('click', function() {
    closeModal1();
    });
    
    }
    function closeModal1() {
    document.getElementById("backdrop1").style.display = "none"
    document.getElementById("exampleModal1").style.display = "none"
    document.getElementById("exampleModal1").classList.remove("show");
}

function saveInfo1() {
    net={
    serial:serial1,
    ip:document.getElementById('p3').value,
    redirect:redirect.checked,
    enabled:enabled.checked,
    type:type.value,
    code:document.getElementById('p5').value,
    test:time.checked,
    time:document.getElementById('p7').value,
    network:document.getElementById('p4').value
    }
    console.log(net);
    $.ajax({
    url: "/update-hik-connect",
    type: "POST",
    dataType: "json",
    contentType: "application/json",
    data: JSON.stringify(net),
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
    //title: 'Good Job!',
    //text: 'Do you want to continue',
    icon: 'success',
    confirmButtonText: 'Ok'
    })
    if(enabled.checked)
    tab.parents("tr").find('td:nth-child(1)').text("Oui");
    else
    tab.parents("tr").find('td:nth-child(1)').text("Non");
    if(redirect.checked)
    tab.parents("tr").find('td:nth-child(3)').text("Oui");
    else
    tab.parents("tr").find('td:nth-child(3)').text("Non");
    if(time.checked){
        tab.parents("tr").find('td:nth-child(8)').text("Oui");
        tab.parents("tr").find('td:nth-child(9)').text(net['time']);
    }
    else
    tab.parents("tr").find('td:nth-child(8)').text("Non");
    tab.parents("tr").find('td:nth-child(7)').text(net['code']);
    
    if(net['network']==2) tab.parents("tr").find('td:nth-child(10)').text("Wired network priority");
    else if(net['network']==3) tab.parents("tr").find('td:nth-child(10)').text("Réseau filaire et Wi-Fi");
    else if(net['network']==4) tab.parents("tr").find('td:nth-child(10)').text("Réseau de données cellulaires");
    else if(net['network']==1) tab.parents("tr").find('td:nth-child(10)').text("Auto");
    if(net['type']=="hostname")
    tab.parents("tr").find('td:nth-child(6)').text(net['ip']);
    else tab.parents("tr").find('td:nth-child(5)').text(net['ip']);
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
        closeModal1();
    }
    });
    
    
}
$("#saveBtn1").click(function(){
    saveInfo1();
});
$("#cancelBtn1").click(function(){
    closeModal1();
});