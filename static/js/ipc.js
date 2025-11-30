var role = document.getElementById("myRole").textContent;
// Get the input field and search button elements
const input1 = document.getElementById('serial2');
const button1 = document.getElementById('search2');
var addIPC = $('.add-ipc');
button1.setAttribute('disabled', '');
// Add an input event listener to the input field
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
$('#show_password1').click(function() {
    var passwordField = $('#ipcpass');
    var passwordFieldType = passwordField.attr('type');
    if (passwordFieldType === 'password') {
    passwordField.attr('type', 'text');
    $(this).html('<i class="bi bi-eye-slash-fill"></i>');
    } else {
    passwordField.attr('type', 'password');
    $(this).html('<i class="bi bi-eye-fill"></i>');
    }
});
$('#show_password2').click(function() {
    var passwordField = $('#ipcpp5');
    var passwordFieldType = passwordField.attr('type');
    if (passwordFieldType === 'password') {
    passwordField.attr('type', 'text');
    $(this).html('<i class="bi bi-eye-slash-fill"></i>');
    } else {
    passwordField.attr('type', 'password');
    $(this).html('<i class="bi bi-eye-fill"></i>');
    }
});
var serial2="";
$("#search2").click(function(){
    $("#datatablesSimple1").DataTable().clear().draw();
    addIPC.hide();
    $(this).attr("disabled", "disabled");
    var device={serial:$("#serial2").val()};
    
    $.ajax({
    url: "/ipc",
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
            $("#search2").removeAttr("disabled");
            serial2=$("#serial2").val();
            addIPC.show();
            Swal.fire({
            title: 'Pas de caméra',
            //text: 'Do you want to continue',
            icon: 'info',
            confirmButtonText: 'Ok'
            })
        }
        else {
            populateDataTable2(response);
            $("#search2").removeAttr("disabled");
            serial2=$("#serial2").val();
            addIPC.show();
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
var simpleTable1;
function populateDataTable2(data) {
    $("#datatablesSimple1").DataTable().clear().draw();
    simpleTable1=$('#datatablesSimple1').DataTable({
        "language": language,
        //paging: false,
        ordering: false,
        //info: false,
        searching: false,
        scrollX: true,
        destroy: true,
        autoWidth: false
      });
    simpleTable1.columns([12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29]).visible(false);
    var row = 1;
   var operation="";
    $.each(data, function (index, value) {
    operation="<a id='edit1' class='edit' title='Modifier' data-toggle='tooltip'><i class='fa-solid fa-pen-to-square'></i></a>\
    ";
    if(value.proxy>0)
        operation+="<a  class='stream' title='Stream' data-toggle='tooltip'><i class='fa fa-video-camera'></i></a>";

    if(role<3)
    operation+="<a id='delete1' class='delete' title='Supprimer' data-toggle='tooltip'><i class='fas fa-trash'></i></a>";
    $('#datatablesSimple1').dataTable().fnAddData( [
        //row,
        /*0*/value.chanid,
        /*1*/value.name,
        /*2*/value.addtype=="ipaddress"? value.ip:value.host,
        /*3*/value.addtype,
        /*4*/value.mport,
        /*5*/value.sport,
        /*6*/value.user,
        /*7*/value.protocol,
        /*8*/value.status ?
        '<span class="badge bg-success">Online</span>' : 
        '<span class="badge bg-danger">Offline</span>',
        value.res,
        value.proxy,
        operation,
        /*value.proxy>0 ? "<a id='edit1' class='edit' title='Modifier' data-toggle='tooltip'><i class='fa-solid fa-pen-to-square'></i></a>\
         <a style='display: none;' class='delete1' title='Supprimer' data-toggle='tooltip'><i class='fas fa-trash'></i></a>\
         <a  class='stream' title='Stream' data-toggle='tooltip'><i class='fa fa-video-camera'></i></a> ":
         "<a id='edit1' class='edit' title='Modifier' data-toggle='tooltip'><i class='fa-solid fa-pen-to-square'></i></a>\
         <a class'delete' title='Supprimer' data-toggle='tooltip'><i class='material-icons'>&#xE872;</i></a>\
         <a style='display: none;' class='delete1' title='Supprimer' data-toggle='tooltip'><i class='fas fa-trash'></i></a>\
         ",*/
        /*13*/value.arm,//1
        /*14*/value.enter,//2
        /*15*/value.exit,//3
        /*16*/value.link,//4
        /*17*/value.linktime,//5
        /*18*/value.report,//6
        /*19*/value.silent,//7
        /*20*/value.stay,//8
        /*21*/value.stayenabled,//9
        /*22*/value.subsys,//10
        /*23*/value.supportsub,//11
        /*24*/value.supportzone,//12
        /*25*/value.timeout,//13
        /*26*/value.timeouttype,//14
        /*27*/value.zonetype ,//15
        /*28*/value.alreadyzone,//16
        /*29*/value.reportEnabled,//17
        /*30*/value.linkzone//18
        ]);

    row++;
    });
}
var tab1;
var rowIndex1 ;
var data1;
$(document).on("click", "#edit1", function(){
    $('input[id^="ipcpp"]').removeClass('error');
    document.getElementById('ipcpp5').value="";
tab1=$(this);
rowIndex1 = $(this).closest('tr').index();
data1 = simpleTable1.columns([12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29]).data();
document.getElementById('ipcp0').value=$(this).parents("tr").find('td:nth-child(1)').text();
document.getElementById('ipcp1').value=$(this).parents("tr").find('td:nth-child(2)').text();
//document.getElementById('ipcpp0').value=$(this).parents("tr").find('td:nth-child(4)').text();
document.getElementById('ipcpp1').value=$(this).parents("tr").find('td:nth-child(3)').text();
document.getElementById('ipcpp2').value=$(this).parents("tr").find('td:nth-child(8)').text();
document.getElementById('ipcpp3').value=$(this).parents("tr").find('td:nth-child(5)').text();
document.getElementById('ipcpp4').value=$(this).parents("tr").find('td:nth-child(7)').text();
document.getElementById('ipcpp6').value=$(this).parents("tr").find('td:nth-child(6)').text();
document.getElementById('ipcp2').value=data1[0][rowIndex1];
document.getElementById('ipcp3').value=data1[14][rowIndex1];

var ul = $('#ipcp4'); // Get the UL element
ul.empty(); // Remove any existing LI elements

var support =data1[10][rowIndex1];
var subsys =data1[9][rowIndex1];

for (var i = 0; i < support.length; i++) {
    var isChecked = subsys.includes(support[i]); // Check if the current support value is in the subsys array
  
    var li = $('<li>'); // Create a new LI element
    var label = $('<label>'); // Create a new label element
    var input = $('<input>').attr({
      type: 'checkbox',
      name: 'ipc4[]',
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
document.getElementById('ipcp5').value=data1[1][rowIndex1];
document.getElementById('ipcp6').value=data1[2][rowIndex1];
document.getElementById('ipcp7').value=data1[7][rowIndex1];
document.getElementById('ipcp8').value=data1[5][rowIndex1];
document.getElementById('ipcp9').value=data1[13][rowIndex1];
document.getElementById('ipcp10').value=data1[12][rowIndex1];
data1[6][rowIndex1] ? $("#ipcp11").prop("checked", true):$("#ipcp11").prop("checked", false);
data1[8][rowIndex1] ? $("#ipcp12").prop("checked", true):$("#ipcp2").prop("checked", false);
/*** */
select = $('#ipcp13');
select.empty();
var asso=data1[3][rowIndex1];
var suppzone=data1[11][rowIndex1];
var assozone=data1[17][rowIndex1];
for (var i = 0; i < suppzone.length; i++) {
  var option = $('<option></option>'); 
  option.text('Zone '+suppzone[i]);
  option.val(suppzone[i]);
  select.append(option);
}
if(assozone.length==1){
    var select1 = document.getElementById('ipcp13');
    var optionExists = Array.from(select1.options).some(function(option) {
    return option.value == assozone[0];
    });
    if(!optionExists){
        var option = $('<option></option>');
        option.text('Zone '+assozone[0]); 
        option.val(assozone[0]);
        select.append(option);  
    }
    select.val(assozone[0]);
}
var option = $('<option></option>'); // Create a new <option> element
option.text('Aucune'); // Set the text for the option
option.val('-1'); // Set the value for the option (if needed)
select.append(option); // Append the option to the select element
if(asso==0) select.val('-1');
data1[16][rowIndex1] ? $("#ipcp14").prop("checked", true):$("#ipcp14").prop("checked", false);
document.getElementById('ipcp15').value=data1[4][rowIndex1];


openModal1();
});
function openModal1() {
    document.getElementById("backdrop2").style.display = "block"
    document.getElementById("exampleModal2").style.display = "block"
    document.getElementById("exampleModal2").classList.add("show");
    const closeButton = document.querySelector('#exampleModal2 .btn-close');
    const modal = new bootstrap.Modal(document.querySelector('#exampleModal2'));

    closeButton.addEventListener('click', function() {
    closeModal1();

    });
    

   /* $('.select2-dropdown').select2({
        dropdownParent: $('#exampleModal2 .modal-body'),
        dropdownPosition: 'below'
      });*/
}
function closeModal1() {
    document.getElementById("backdrop2").style.display = "none"
    document.getElementById("exampleModal2").style.display = "none"
    document.getElementById("exampleModal2").classList.remove("show");
}
$("#saveBtn2").click(function(){
    var ip=document.getElementById('ipcpp1');
    var ip1=document.getElementById('ipcpp1').value;
    var port=document.getElementById('ipcpp3');
    var port1=document.getElementById('ipcpp3').value;
    var name=document.getElementById('ipcpp4');
    var name1=document.getElementById('ipcpp4').value;
    var pass=document.getElementById('ipcpp5');
    var pass1=document.getElementById('ipcpp5').value;
    var test=true;
    if(!isValidIPAddress(ip1,ip)) test=false;
    if(!isValidPort(port1,port)) test=false;
    if(!isValidName(name1,name,1,32)) test=false;
    if(!isValidPassword(pass1,pass,2,16)) test=false;
    if (test==false) return;
    var param={
        serial:serial2,
        chanid:document.getElementById('ipcp0').value,
        name:document.getElementById('ipcp1').value,
        arm:document.getElementById('ipcp2').value,
        enter:document.getElementById('ipcp5').value,
        exit:document.getElementById('ipcp6').value,
        reportEnabled:document.getElementById('ipcp14').checked,
        linktime:document.getElementById('ipcp15').value,
        report:document.getElementById('ipcp8').value,
        silent:document.getElementById('ipcp11').checked,
        stay:document.getElementById('ipcp7').value,
        stayenabled:document.getElementById('ipcp12').checked,
        timeout:document.getElementById('ipcp10').value,
        timeouttype:document.getElementById('ipcp9').value,
        zonetype:document.getElementById('ipcp3').value,
        ////
        //addtype:document.getElementById('ipcpp0').value,
        ip: document.getElementById('ipcpp1').value,
        //host:document.getElementById('ipcpp0').value=="hostname"? document.getElementById('ipcpp1').value:"",
        protocol:document.getElementById('ipcpp2').value,
        mport:document.getElementById('ipcpp3').value,
        user:document.getElementById('ipcpp4').value,
        pass:document.getElementById('ipcpp5').value,
        sport:document.getElementById('ipcpp6').value,
        linkzone:document.getElementById('ipcp13').value
    
    
    
    }
    var checkedIds = [];
    var checkboxes = $('#ipcp4 input[type=checkbox]');
    checkboxes.each(function() {
    if (this.checked) {
        checkedIds.push(this.id);
    }
    });
    param["subsys"]=checkedIds;
    console.log(param);
    $.ajax({
        url: "/update-ipc",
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
        /*tab.parents("tr").find('td:nth-child(2)').text(param["name"]);
        tab.parents("tr").find('td:nth-child(3)').text(param["ip"]);
        tab.parents("tr").find('td:nth-child(5)').text(param["port"]);
        tab.parents("tr").find('td:nth-child(7)').text(param["name"]);
        tab.parents("tr").find('td:nth-child(8)').text(param["protocol"]);
        simpleTable1.cell(rowIndex,18).data(document.getElementById('sirenp7').value );
        document.getElementById('sirenp9').checked ? simpleTable1.cell(rowIndex,17).data(1):simpleTable1.cell(rowIndex,17).data(0);
        document.getElementById('sirenp10').checked ? simpleTable1.cell(rowIndex,11).data(1):simpleTable1.cell(rowIndex,11).data(0);
        document.getElementById('sirenp11').checked ? simpleTable1.cell(rowIndex,10).data(1):simpleTable1.cell(rowIndex,10).data(0);
        document.getElementById('sirenp12').checked ? simpleTable1.cell(rowIndex,13).data(1):simpleTable1.cell(rowIndex,13).data(0);
        document.getElementById('sirenp13').checked ? simpleTable1.cell(rowIndex,8).data(1):simpleTable1.cell(rowIndex,8).data(0);
        document.getElementById('sirenp14').checked ? simpleTable1.cell(rowIndex,9).data(1):simpleTable1.cell(rowIndex,9).data(0);
        document.getElementById('sirenp15').checked ? simpleTable1.cell(rowIndex,12).data(1):simpleTable1.cell(rowIndex,12).data(0);
        document.getElementById('sirenp16').checked ?simpleTable1.cell(rowIndex,15).data(1):simpleTable1.cell(rowIndex,15).data(0);
        simpleTable1.cell(rowIndex,16).data(document.getElementById('sirenp17').value);
        simpleTable1.cell(rowIndex,14).data(document.getElementById('sirenp18').value);
        const arrOfNum = checkedIds.map(str => {
        return parseInt(str, 10);
        });
        simpleTable1.cell(rowIndex,19).data(arrOfNum);
        // Redraw the table
        simpleTable1.draw();*/
        document.getElementById('serial2').value=param["serial"];
        document.getElementById('search2').click();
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
});
$("#cancelBtn2").click(function(){
    closeModal1();
});
/****NEW IPC *********** */
$(".add-ipc").click(function(){
    document.getElementById('ipcip').value="";
    document.getElementById('ipcport').value="";
    document.getElementById('ipcuser').value="";
    document.getElementById('ipcpass').value="";
    if (document.getElementById('ipcip').classList.contains('error')) {
        document.getElementById('ipcip').classList.remove('error');
    }
    
    if (document.getElementById('ipcport').classList.contains('error')) {
        document.getElementById('ipcport').classList.remove('error');
    }
    
    if (document.getElementById('ipcuser').classList.contains('error')) {
        document.getElementById('ipcuser').classList.remove('error');
    }
    
    if (document.getElementById('ipcpass').classList.contains('error')) {
        document.getElementById('ipcpass').classList.remove('error');
    }
    openModalIpc();
});
function openModalIpc() {
    document.getElementById("backdropIpc").style.display = "block"
    document.getElementById("exampleModalIpc").style.display = "block"
    document.getElementById("exampleModalIpc").classList.add("show");
    const closeButton = document.querySelector('#exampleModalIpc .btn-close');
    const modal = new bootstrap.Modal(document.querySelector('#exampleModalIpc'));

    closeButton.addEventListener('click', function() {
    closeModalIpc();
    });
}
function closeModalIpc() {
    document.getElementById("backdropIpc").style.display = "none"
    document.getElementById("exampleModalIpc").style.display = "none"
    document.getElementById("exampleModalIpc").classList.remove("show");
}
$("#saveBtnIpc").click(function(){
    var ip=document.getElementById('ipcip');
    var ip1=document.getElementById('ipcip').value;
    var port=document.getElementById('ipcport');
    var port1=document.getElementById('ipcport').value;
    var name=document.getElementById('ipcuser');
    var name1=document.getElementById('ipcuser').value;
    var pass=document.getElementById('ipcpass');
    var pass1=document.getElementById('ipcpass').value;
    var test=true;
    if(!isValidIPAddress(ip1,ip)) test=false;
    if(!isValidPort(port1,port)) test=false;
    if(!isValidName(name1,name,1,32)) test=false;
    if(!isValidPassword(pass1,pass,2,16)) test=false;
    if (test==false) return;
    let timerInterval
    Swal.fire({
      title: 'Ajout d’une caméra résau...',
      timerProgressBar: true,
      allowOutsideClick: false,
      allowEscapeKey: false,
       didOpen: () => {
        Swal.showLoading()

      }
    })
    var param={
    serial:serial2,
    ip:document.getElementById('ipcip').value,
    protocol:document.getElementById('ipcprotocol').value,
    user:document.getElementById('ipcuser').value,
    pass:document.getElementById('ipcpass').value,
    port:document.getElementById('ipcport').value
    }

    $.ajax({
    url: "/add-ipc",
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
        else{
        Swal.fire({
        //title: 'Good Job!',
        //text: 'Do you want to continue',
        icon: 'success',
        confirmButtonText: 'Ok'
        })
        document.getElementById('serial2').value=param["serial"];
        document.getElementById('search2').click();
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

    closeModalIpc();

});
$("#cancelBtnIpc").click(function(){

    closeModalIpc();
});
///STREAM
$(document).on("click", ".stream", function(){
    tab1=$(this);
    rowIndex1 = $(this).closest('tr').index();
    var param={
        serial:serial2,
        id:$(this).parents("tr").find('td:nth-child(11)').text(),
        chanid:$(this).parents("tr").find('td:nth-child(1)').text()
    }
    $.ajax({
        url: "/ipc-stream",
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
        var data = JSON.parse(JSON.stringify(response));
        //document.getElementById('streamid').value=param["id"];
        openModalStream(data);
    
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
});
function openModalStream(data) {
    document.getElementById('streamid').value=data.input;
    document.getElementById('streamtype').value=data.type;
    document.getElementById('streamdebit').value=data.debit;
    // Get the select element by its ID
    var selectwidth = document.getElementById('streamwidth');
    var selectheight = document.getElementById('streamheight');
    var selectfront = document.getElementById('streamfront');
    var selectafter = document.getElementById('streamafter');
    var select = $('#streamreso');
    select.empty();
    select=document.getElementById("streamreso");

    var w= data.width;
    var h=data.height;
    var array = w.split(",");
    var array1=h.split(",");
    for (var i = 0; i < array.length; i++) {
        var option = document.createElement("option");
        option.textContent = array[i]+'*'+array1[i];
        option.value = array[i];
        option.setAttribute('atr1', array[i]);
        option.setAttribute('atr2', array1[i]);
        select.appendChild(option);
    }
    select.value=data.resowidth;
    /*array.forEach(function(value) {
    var option = document.createElement('option');
    option.text = value;
    option.value = value;
    selectwidth.appendChild(option);
    });
    array1.forEach(function(value) {
    var option = document.createElement('option');
    option.text = value;
    option.value = value;
    selectheight.appendChild(option);
    });*/
    data.after1.forEach(function(value) {
    var option = document.createElement('option');
    option.text = value;
    option.value = value;
    selectafter.appendChild(option);
    });
    data.front1.forEach(function(value) {
    var option = document.createElement('option');
    option.text = value;
    option.value = value;
    selectfront.appendChild(option);
    });
    //selectwidth.value=data.resowidth;
    //selectheight.value=data.resoheight;
    selectafter.value=data.after;
    selectfront.value=data.front;
    document.getElementById("backdropStream").style.display = "block"
    document.getElementById("exampleModalStream").style.display = "block"
    document.getElementById("exampleModalStream").classList.add("show");
    const closeButton = document.querySelector('#exampleModalStream .btn-close');
    const modal = new bootstrap.Modal(document.querySelector('#exampleModalStream'));

    closeButton.addEventListener('click', function() {
    closeModalStream();
    });
}
function closeModalStream() {
    document.getElementById("backdropStream").style.display = "none"
    document.getElementById("exampleModalStream").style.display = "none"
    document.getElementById("exampleModalStream").classList.remove("show");
}
$("#saveBtnStream").click(function(){
    var selectElement = document.getElementById("streamreso");
    var param={
    serial:serial2,
    id:tab1.parents("tr").find('td:nth-child(11)').text(),
    chanid:tab1.parents("tr").find('td:nth-child(1)').text(),
    input:document.getElementById('streamid').value,
    type:document.getElementById('streamtype').value,
    debit:document.getElementById('streamdebit').value,
    front:document.getElementById('streamfront').value,
    after:document.getElementById('streamafter').value,
    width:selectElement.options[selectElement.selectedIndex].getAttribute('atr1'),
    height:selectElement.options[selectElement.selectedIndex].getAttribute('atr2')
    }

    $.ajax({
    url: "/update-ipc-stream",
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
    },
    complete: function () {
        // Close the modal here (assuming closeModal1 is a function to close the modal)
        closeModalIpc();
    }
    });

    

});
$("#cancelBtnStream").click(function(){

    closeModalStream();
});
/***Delete************** */
 // Delete row on delete button click
 $(document).on("click", "#delete1", function(){
    var index = $(this).closest("tr").index();
    var user={
        serial:serial2,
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
        url: "/delete-ipc",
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
            $("#datatablesSimple1").DataTable().row(index).remove().draw();
            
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
const ipcSelect=document.getElementById('ipcp15');
const linkTime = [ 10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 120, 130, 140, 150, 160, 170, 180, 190, 200, 210, 220, 230, 240, 250, 260, 270, 280, 290, 300, 310, 320, 330, 340, 350, 360, 370, 380, 390, 400, 410, 420, 430, 440, 450, 460, 470, 480, 490, 500, 510, 520, 530, 540, 550, 560, 570, 580, 590, 600, 610, 620, 630, 640, 650, 660, 670, 680, 690, 700, 710, 720, 730, 740, 750, 760, 770, 780, 790, 800, 810, 820, 830, 840, 850, 860, 870, 880, 890, 900, 910, 920, 930, 940, 950, 960, 970, 980, 990, 1000, 1010, 1020, 1030, 1040, 1050, 1060, 1070, 1080, 1090, 1100, 1110, 1120, 1130, 1140, 1150, 1160, 1170, 1180, 1190, 1200, 1210, 1220, 1230, 1240, 1250, 1260, 1270, 1280, 1290, 1300, 1310, 1320, 1330, 1340, 1350, 1360, 1370, 1380, 1390, 1400, 1410, 1420, 1430, 1440, 1450, 1460, 1470, 1480, 1490, 1500, 1510, 1520, 1530, 1540, 1550, 1560, 1570, 1580, 1590, 1600, 1610, 1620, 1630, 1640, 1650, 1660, 1670, 1680, 1690, 1700, 1710, 1720, 1730, 1740, 1750, 1760, 1770, 1780, 1790, 1800, 1810, 1820, 1830, 1840, 1850, 1860, 1870, 1880, 1890, 1900, 1910, 1920, 1930, 1940, 1950, 1960, 1970, 1980, 1990, 2000, 2010, 2020, 2030, 2040, 2050, 2060, 2070, 2080, 2090, 2100, 2110, 2120, 2130, 2140, 2150, 2160, 2170, 2180, 2190, 2200, 2210, 2220, 2230, 2240, 2250, 2260, 2270, 2280, 2290, 2300, 2310, 2320, 2330, 2340, 2350, 2360, 2370, 2380, 2390, 2400, 2410, 2420, 2430, 2440, 2450, 2460, 2470, 2480, 2490, 2500, 2510, 2520, 2530, 2540, 2550, 2560, 2570, 2580, 2590, 2600, 2610, 2620, 2630, 2640, 2650, 2660, 2670, 2680, 2690, 2700, 2710, 2720, 2730, 2740, 2750, 2760, 2770, 2780, 2790, 2800, 2810, 2820, 2830, 2840, 2850, 2860, 2870, 2880, 2890, 2900, 2910, 2920, 2930, 2940, 2950, 2960, 2970, 2980, 2990, 3000, 3010, 3020, 3030, 3040, 3050, 3060, 3070, 3080, 3090, 3100, 3110, 3120, 3130, 3140, 3150, 3160, 3170, 3180, 3190, 3200, 3210, 3220, 3230, 3240, 3250, 3260, 3270, 3280, 3290, 3300, 3310, 3320, 3330, 3340, 3350, 3360, 3370, 3380, 3390, 3400, 3410, 3420, 3430, 3440, 3450, 3460, 3470, 3480, 3490, 3500, 3510, 3520, 3530, 3540, 3550, 3560, 3570, 3580, 3590, 3600 ];
linkTime.forEach((seconds) => {
  const option = document.createElement('option');
  option.value = seconds;
  option.textContent =  seconds + ' seconds';
  ipcSelect.appendChild(option);
});