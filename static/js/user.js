// Get the input field and search button elements
const input = document.getElementById('serial1');
const button = document.getElementById('search1');
const pass1 = document.getElementById('userp3');
const pass2 = document.getElementById('userp4');
const pass3 = document.getElementById('userpp3');
const pass4 = document.getElementById('userpp4');
/*const inputZone = document.getElementById('zoneSerial');
const buttonZone = document.getElementById('saveBtnZone');*/
var addUser = $('.add-user');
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
pass1.addEventListener('input', function(event) {
    // Check if the value matches the specified pattern
    const isValid = event.target.validity.valid;
    
    // Toggle the invalid feedback and button disabled state
    if (isValid) {
        pass1.classList.remove('is-invalid');

    } else {
        pass1.classList.add('is-invalid');

    }
});
pass2.addEventListener('input', function(event) {
    // Check if the value matches the specified pattern
    const isValid = event.target.validity.valid;
    
    // Toggle the invalid feedback and button disabled state
    if (isValid) {
        pass2.classList.remove('is-invalid');

    } else {
        pass2.classList.add('is-invalid');

    }
});
pass3.addEventListener('input', function(event) {
    // Check if the value matches the specified pattern
    const isValid = event.target.validity.valid;
    
    // Toggle the invalid feedback and button disabled state
    if (isValid) {
        pass3.classList.remove('is-invalid');

    } else {
        pass3.classList.add('is-invalid');

    }
});
pass4.addEventListener('input', function(event) {
    // Check if the value matches the specified pattern
    const isValid = event.target.validity.valid;
    
    // Toggle the invalid feedback and button disabled state
    if (isValid) {
        pass4.classList.remove('is-invalid');

    } else {
        pass4.classList.add('is-invalid');

    }
});
// Function to handle password input
function handlePasswordInput() {
    const inputValue = this.value; // Get the value of the current input element
  
    // You can add your logic here to process the password input.
    console.log(`Password entered: ${inputValue}`);
  }
/*buttonZone.setAttribute('disabled', '');
// Add an input event listener to the input field
inputZone.addEventListener('input', function(event) {
    // Check if the value matches the specified pattern
    const isValid = event.target.validity.valid;
  
    // Toggle the invalid feedback and button disabled state
    if (isValid) {
      inputZone.classList.remove('is-invalid');
      buttonZone.removeAttribute('disabled');
    } else {
      inputZone.classList.add('is-invalid');
      buttonZone.setAttribute('disabled', '');
    }
});*/
/********/
$('#show_password1').click(function() {
    var passwordField = $('#userp3');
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
    var passwordField = $('#userp4');
    var passwordFieldType = passwordField.attr('type');
    if (passwordFieldType === 'password') {
    passwordField.attr('type', 'text');
    $(this).html('<i class="bi bi-eye-slash-fill"></i>');
    } else {
    passwordField.attr('type', 'password');
    $(this).html('<i class="bi bi-eye-fill"></i>');
    }
});
$('#show_passwordd1').click(function() {
    var passwordField = $('#userpp3');
    var passwordFieldType = passwordField.attr('type');
    if (passwordFieldType === 'password') {
    passwordField.attr('type', 'text');
    $(this).html('<i class="bi bi-eye-slash-fill"></i>');
    } else {
    passwordField.attr('type', 'password');
    $(this).html('<i class="bi bi-eye-fill"></i>');
    }
});
$('#show_passwordd2').click(function() {
    var passwordField = $('#userpp4');
    var passwordFieldType = passwordField.attr('type');
    if (passwordFieldType === 'password') {
    passwordField.attr('type', 'text');
    $(this).html('<i class="bi bi-eye-slash-fill"></i>');
    } else {
    passwordField.attr('type', 'password');
    $(this).html('<i class="bi bi-eye-fill"></i>');
    }
});

var serial="";
$("#search1").click(function(){
//$('#master').prop('checked', false); 
$("#datatablesSimple3").DataTable().clear().draw();
$(this).attr("disabled", "disabled");
addUser.hide();
var device={serial:$("#serial1").val()};
//console.log($("#serial1").val());
$.ajax({
url: "/users",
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
    addUser.show();
    serial=$("#serial1").val();
    Swal.fire({
    title: 'Pas de utilisateur',
    //text: 'Do you want to continue',
    icon: 'info',
    confirmButtonText: 'Ok'
    })
    }
    else {
        populateDataTable(response);
        addUser.show();
        $("#search1").removeAttr("disabled");
        serial=$("#serial1").val();
       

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
function populateDataTable(data) {
    $("#datatablesSimple3").DataTable().clear().draw();
    simpleTable=$('#datatablesSimple3').DataTable({
        "language": language,
        //paging: false,
        ordering: false,
        //info: false,
        scrollX: true,
        destroy: true,
        
        //searching: false,
        autoWidth: false
    });
    simpleTable.columns([13,14,15,16,17,18,19,20,21]).visible(false);
    var row = 1;

    $.each(data, function (index, value) {
    $('#datatablesSimple3').dataTable().fnAddData( [
        
        /*0*/value.id,
        /*1*/value.no,
        /*2*/value.name,
        /*12*/value.enabled?'Oui':'Non',
        /*3*/value.level,
        /*4*/value.type,
        /*5*/value.operate==1?'Newtork user':(value.operate==2?'Keypad user':'Network&Keypad user'),
        /*7*/value.single?'Onetime':"Permenant", //0
        /*8*/value.duress?'Invalid':'Valid', //1
        /*9*/value.keypad?'Invalid':'Valid',
        /*10*/' <i class="fa-solid fa-mobile"></i> '+value.keyfob.length+' <i class="fa-solid fa-tags"></i> '+value.tag.length,
        /*11*/'<button class="edit1 btn btn-info btn-sm details-control">User Permissions</button>',
        "<a class='edit' title='User Edit' data-toggle='tooltip'><i class='fa-solid fa-pen-to-square'></i></a>",
        /*'<a class="delete" title="Supprimer" data-toggle="tooltip"><i class="material-icons">&#xE872;</i></a>'*/
        value.tag,
        value.keyfob,
        value.remote,
        value.local,
        new Map(Object.entries(value.perm)),
        value.supportLinkageSubSystemList,
        value.subSystem,
        value.local_supportLinkageSubSystemList,
        value.local_subSystem



        
    ]);

    row++;
    });

}
function populateDataTable1(data) {
    var newRow=[];
    $.each(data, function (index, value) {
        newRow = [
        
        /*0*/value.id,
        /*1*/value.no,
        /*2*/value.name,
        /*12*/value.enabled?'Oui':'Non',
        /*3*/value.level,
        /*4*/value.type,
        /*5*/value.operate==1?'Newtork user':(value.operate==2?'Keypad user':'Network&Keypad user'),
        /*7*/value.single?'Onetime':"Permenant", //0
        /*8*/value.duress?'Invalid':'Valid', //1
        /*9*/value.keypad?'Invalid':'Valid',
        /*10*/'<i class="fa-solid fa-tags" ></i> '+value.tag.length+' <i class="fa-solid fa-mobile"></i> '+value.keyfob.length,
        /*11*/'<button class="edit1 btn btn-info btn-sm details-control">User Permissions</button>',
        "<a class='edit' title='User Edit' data-toggle='tooltip'><i class='fa-solid fa-pen-to-square'></i></a>"+
        '<a class="delete" title="Supprimer" data-toggle="tooltip"><i class="material-icons">&#xE872;</i></a>',
        value.tag,
        value.keyfob,
        value.remote,
        value.local,
        new Map(Object.entries(value.perm)),
        value.supportLinkageSubSystemList,
        value.subSystem,
        value.local_supportLinkageSubSystemList,
        value.local_subSystem
        ];
    });
    $("#datatablesSimple3").DataTable().row.add(newRow).draw();

}
// Edit row on edit button click
var tab;
var rowIndex ;
var data;
$(document).on("click", ".edit", function(){
    tab=$(this);
    rowIndex = $(this).closest('tr').index();
    data = simpleTable.columns([13,14]).data();
    document.getElementById('userp1').value =$(this).parents("tr").find('td:nth-child(1)').text();
    document.getElementById('userp2').value =$(this).parents("tr").find('td:nth-child(3)').text();
    document.getElementById('userp3').value ="";
    if($('#userp3').attr('type')=="text")
    $('#show_password1').click();
    document.getElementById('userp4').value ="";
    if($('#userp4').attr('type')=="text")
    $('#show_password2').click();
    var ul = $('#userp5'); // Get the UL element
    ul.empty(); // Remove any existing LI elements
    var col=data[0][rowIndex];
    for(var i=0;i<col.length;i++){
        var li = $('<li>').attr({
        class:'list-group-item'
        });
        var label = $('<label>');
        var input = $('<input>').attr({
        class: 'form-check-input me-1',
        type: 'checkbox',
        text: col[i],
        id:col[i],
        value:col[i],
        checked:true,
        disabled:true
        });
        label.append(input);
        label.append(col[i]);
        li.append(label);
        ul.append(li);
  
    }
    /**** */
    ul = $('#userp6'); // Get the UL element
    ul.empty(); // Remove any existing LI elements
    col=data[1][rowIndex];
    for(var i=0;i<col.length;i++){
        var li = $('<li>').attr({
        class:'list-group-item'
        });
        var label = $('<label>');
        var input = $('<input>').attr({
        class: 'form-check-input me-1',
        type: 'checkbox',
        text: col[i],
        id:col[i],
        value:col[i],
        checked:true,
        disabled:true
        });
        label.append(input);
        label.append(col[i]);
        li.append(label);
        ul.append(li);
    }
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
    var password = $("#userp3").val();
    if (!isPasswordValid(password))
    $("#userp3").addClass("is-invalid");
    else
    $("#userp3").removeClass("is-invalid");
    var password1 = $("#userp4").val();
    if (!isPasswordValid(password1))
    $("#userp4").addClass("is-invalid");
    else
    $("#userp4").removeClass("is-invalid");
    if($("#userp3").hasClass("is-invalid") || $("#userp4").hasClass("is-invalid"))
        return;
    var param={
        serial:serial,
        id:tab.parents("tr").find('td:nth-child(1)').text(),
        name:tab.parents("tr").find('td:nth-child(3)').text(),
        enabled:tab.parents("tr").find('td:nth-child(4)').text()==="Yes"?1:0,
        tag:[],
        keyfopb:[],
        operate:tab.parents("tr").find('td:nth-child(7)').text()=='Newtork user'?1:(tab.parents("tr").find('td:nth-child(7)').text()=="Keypad user"?2:3),
        single:tab.parents("tr").find('td:nth-child(8)').text()=='Onetime'?1:0
    };
    if(password!=="") param["keypad"]=password;
    if(password1!=="") param["duress"]=password1;
    var checkedIds = [];
    var checkboxes = $('#userp5 input[type=checkbox]');
    checkboxes.each(function() {
    if (this.checked) {
        checkedIds.push(parseInt(this.id));
    }
    });
    param["tag"]=checkedIds;
    checkedIds = [];
    checkboxes = $('#userp6 input[type=checkbox]');
    checkboxes.each(function() {
    if (this.checked) {
        checkedIds.push(parseInt(this.id));
    }
    });
    param["keyfob"]=checkedIds;
    console.log(param);
    $.ajax({
        url: "/update-user",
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
        updateParam(param);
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
    closeModal();
});
function updateParam(param){
    simpleTable.cell(rowIndex,13).data(param.tag);
    simpleTable.cell(rowIndex,14).data(param.keyfob);
    
}
///permission
$(document).on("click", ".edit1", function(){
    tab=$(this);
    rowIndex = $(this).closest('tr').index();
    data = simpleTable.columns([15,16,17,18,19,20,21]).data();
    const remoteDiv=document.querySelectorAll('div.remote');
    const localDiv=document.querySelectorAll('div.local');
    document.getElementById('permp1').value =$(this).parents("tr").find('td:nth-child(1)').text();
    if(data[0][rowIndex]===0){
        remoteDiv.forEach((element)=>{
            element.classList.add('d-none');
        });
    }
    else{
        remoteDiv.forEach((element)=>{
            element.classList.remove('d-none');
        });
    }
    //
    if(data[1][rowIndex]===0){
        localDiv.forEach((element)=>{
            element.classList.add('d-none');
        });
    }
    else{
        localDiv.forEach((element)=>{
            element.classList.remove('d-none');
        });
    }
    for (let [key, value] of data[2][rowIndex]) {
        value?$('#'+key).prop("checked",true):$('#'+key).prop("checked",false);
        //document.getElementById(key).value =value;
    }
    var ul = $('#permp2');
    ul.empty(); 
    var subsys=[];
    var support=[];
    if(data[0][rowIndex]!=0){
        subsys=data[4][rowIndex];
        support=data[3][rowIndex];
    }
    else if(data[1][rowIndex]!=0){
        subsys=data[6][rowIndex];
        support=data[5][rowIndex];
    }
    if(subsys.length==0 && support.length==0){
        var li = $('<li>').addClass('common') // Create a new LI element
        var label = $('<label>'); // Create a new label element
        var input = $('<input>').attr({
        type: 'checkbox',
        name: 'permp2[]',
        id:-1,
        value:-1,
        class: 'form-check-input',
        disabled:true,
        checked: true// Set the checked property based on whether or not the support value is in the subsys array
        });// Create a new checkbox input element
    
        label.append(input); // Append the checkbox input element to the label
        label.append(' All '); // Append the support value to the label
        li.append(label); // Append the label to the LI element
        ul.append(li);
        
    }
    else{
    for (var i = 0; i < support.length; i++) {
        var isChecked = subsys.includes(support[i]); // Check if the current support value is in the subsys array
    
        var li = $('<li>').addClass('common') // Create a new LI element
        var label = $('<label>'); // Create a new label element
        var input = $('<input>').attr({
        type: 'checkbox',
        name: 'permp2[]',
        id:support[i],
        value:support[i],
        class: 'form-check-input',
        checked: isChecked // Set the checked property based on whether or not the support value is in the subsys array
        });// Create a new checkbox input element
    
        label.append(input); // Append the checkbox input element to the label
        label.append(' Subsys ' + support[i]); // Append the support value to the label
        li.append(label); // Append the label to the LI element
        ul.append(li); // Append the LI element to the UL list
    }
    }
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
    UserType();
}
function closeModal1() {
    document.getElementById("backdrop2").style.display = "none"
    document.getElementById("exampleModal2").style.display = "none"
    document.getElementById("exampleModal2").classList.remove("show");
}
$("#saveBtn2").click(function(){
    var password = $("#userp3").val();
    if (password !== "" && (password.length < 4 || password.length > 6))
    $("#userp3").addClass("is-invalid");
    else
    $("#userp3").removeClass("is-invalid");
    var password1 = $("#userp4").val();
    if (password1 !== "" && (password1.length < 4 || password1.length > 6))
    $("#userp4").addClass("is-invalid");
    else
    $("#userp4").removeClass("is-invalid");
    if($("#userp3").hasClass("is-invalid") || $("#userp4").hasClass("is-invalid"))
        return;
    var param={
        serial:serial,
        id:tab.parents("tr").find('td:nth-child(1)').text(),
        type:tab.parents("tr").find('td:nth-child(5)').text(),
        subtype:tab.parents("tr").find('td:nth-child(6)').text(),
        local:data[1][rowIndex],
        remote:data[0][rowIndex]
    
    };
    param["perm"]={};
    for (let [key, value] of data[2][rowIndex]) {
        param["perm"][key]=document.getElementById(key).checked;
    }
    var checkedIds = [];
    var checkboxes = $('#permp2 input[type=checkbox]');
    checkboxes.each(function() {
    if (this.checked) {
        checkedIds.push(parseInt(this.id));
    }
    });
    param["subSys"]=checkedIds;
    console.log(param);
    $.ajax({
        url: "/update-user-perm",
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
        updateParam1(param);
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
function updateParam1(param){
    var map=new Map(Object.entries(param.perm));
    simpleTable.cell(rowIndex,17).data(map);
    if(param.local==1) simpleTable.cell(rowIndex,21).data(param.subSys);
    if(param.remote==1) simpleTable.cell(rowIndex,19).data(param.subSys);

}
function UserType(){
    if(tab.parents("tr").find('td:nth-child(5)').text()=="operator"){
        $("#modalPerm input[type='checkbox']").prop("disabled", false);
        $(".modal-footer button").show();
        var ids=[];
        //remote
        if(data[0][rowIndex]==1){
            ids=["parameterCfg","restartShutdown","upgrade","subSysManagement"];
        }
        //local
        else if(data[1][rowIndex]==1){
            ids=["ptz"];
        }
        ids.forEach(function(id) {
            $("#" + id).closest("li").addClass("d-none");

        });
    
    }
    else{
        $("#modalPerm input[type='checkbox']").prop("disabled", true);
        $(".modal-footer button").hide();
        var ids=[];
        //remote
        if(data[0][rowIndex]==1){
            ids=["parameterCfg","restartShutdown","upgrade","subSysManagement"];
        }
        //local
        else if(data[1][rowIndex]==1){
            ids=["ptz"];
        }
        ids.forEach(function(id) {
            $("#" + id).closest("li").removeClass("d-none");
        });
    }
}
 // Delete row on delete button click
 $(document).on("click", ".delete", function(){
    var index = $(this).closest("tr").index();
    var user={
        serial:serial,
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
        url: "/delete-user",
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
            'User has been deleted.',
            'success'
            )
            $("#datatablesSimple3").DataTable().row(index).remove().draw();
            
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
/****NEW USER *********** */

$(".add-user").click(function(){
    userValidity();
    document.getElementById('userpp1').value=""
    openModalUser();
});
function openModalUser(){
    document.getElementById("backdropUser").style.display = "block"
    document.getElementById("exampleModalUser").style.display = "block"
    document.getElementById("exampleModalUser").classList.add("show");
    const closeButton = document.querySelector('#exampleModalUser .btn-close');
    const modal = new bootstrap.Modal(document.querySelector('#exampleModalUser'));

    closeButton.addEventListener('click', function() {
    closeModalUser();
    });
}
function closeModalUser() {
    document.getElementById("backdropUser").style.display = "none"
    document.getElementById("exampleModalUser").style.display = "none"
    document.getElementById("exampleModalUser").classList.remove("show");
}
$("#saveBtnUser").click(function(){
    var name=$("#userpp1").val();
    if (!isNameValid(name))
    $("#userpp1").addClass("is-invalid");
    else
    $("#userpp1").removeClass("is-invalid");
    var password = $("#userpp3").val();
    if (!isPasswordValid(password))
    $("#userpp3").addClass("is-invalid");
    else
    $("#userpp3").removeClass("is-invalid");
    var password1 = $("#userpp4").val();
    if (!isPasswordValid(password1))
    $("#userpp4").addClass("is-invalid");
    else
    $("#userpp4").removeClass("is-invalid");
    if($("#userpp3").hasClass("is-invalid") || $("#userpp4").hasClass("is-invalid") || $("#userpp1").hasClass("is-invalid"))
        return;
    var param={
        serial:serial,
        name:name,
        single: $("#userpp2").val()
    }
    if(password!=="") param["keypad"]=password;
    if(password1!=="") param["duress"]=password1;
    
    Swal.fire({
        title: 'Ajout de l’utilisateur...',
        timerProgressBar: true,
        allowOutsideClick: false,
        allowEscapeKey: false,
         didOpen: () => {
          Swal.showLoading()
  
        }
      })
      
  
      $.ajax({
      url: "/add-user",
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
      populateDataTable1(response)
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
      },
      complete: function () {
          closeModalUser();
      }
      });
  
      
  
});
$("#cancelBtnUser").click(function(){

    closeModalUser();
});
function userValidity(){
    if(document.getElementById('userpp2').value==0){
        $("#userpp4").closest("li").removeClass("d-none");
    }
    else{
        $("#userpp4").closest("li").addClass("d-none");
    }
    document.getElementById('userpp4').value="";
}
var valid = document.getElementById('userpp2');
valid.addEventListener('change', function(event) {
userValidity();

});
function isPasswordValid(password) {
    // Regular expression to check for numeric characters only
    const numericRegex = /^[0-9]+$/;

    // Check password length
    if (password.length >= 4 && password.length <= 6) {
        // Check if the password contains only numeric characters
        if (numericRegex.test(password)) {
            return true;
        } else {
            return false;
        }
    }
    else if(password=="") return true;
    else {
        return false;
    }
}
function isNameValid(name) {
    // Regular expression to check for alphanumeric characters
    const alphanumericRegex = /^[a-zA-Z0-9]+$/;

    // Check name length and alphanumeric characters
    if (name.length > 0 && alphanumericRegex.test(name)) {
        return true;
    } else {
        return false;
    }
}