// Get the input field and search button elements
const input5 = document.getElementById('serial5');
const button5 = document.getElementById('search5');
//const buttonSave = document.getElementById('saveBtn1');
button5.setAttribute('disabled', '');
var addKeyfob = $('.add-keyfob');
// Add an input event listener to the input field
input5.addEventListener('input', function(event) {
    // Check if the value matches the specified pattern
    const isValid = event.target.validity.valid;
  
    // Toggle the invalid feedback and button disabled state
    if (isValid) {
      input5.classList.remove('is-invalid');
      button5.removeAttribute('disabled');
    } else {
      input5.classList.add('is-invalid');
      button5.setAttribute('disabled', '');
    }
});
var serial5="";
$("#search5").click(function(){
    $("#datatablesSimple5").DataTable().clear().draw();
    addKeyfob.hide();
    $(this).attr("disabled", "disabled");
    var device={serial:$("#serial5").val()};
    
    $.ajax({
    url: "/keyfob",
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
            $("#search5").removeAttr("disabled");
            serial5=$("#serial5").val();
            addKeyfob.show();
            Swal.fire({
            title: 'Pas de télécommande',
            //text: 'Do you want to continue',
            icon: 'info',
            confirmButtonText: 'Ok'
            })
        }
        else {
            populateDataTable5(response);
            $("#search5").removeAttr("disabled");
            serial5=$("#serial5").val();
            addKeyfob.show();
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

    $("#search5").removeAttr("disabled");
});
var simpleTable5;
function populateDataTable5(data) {
    $("#datatablesSimple5").DataTable().clear().draw();
    simpleTable5=$('#datatablesSimple5').DataTable({
        "language": language,
        //paging: false,
        ordering: false,
        //info: false,
        //searching: false,
        scrollX: true,
        destroy: true,
        autoWidth: false
    });
    simpleTable5.columns([10,11,12,13,14]).visible(false);
    var status="";
    $.each(data["keyfob"], function (index, value) {
        
    if(value.charge=="normal"){
        status='<span class="badge bg-success">'+value.charge+'</span>';
    }
    else{
        status='<span class="badge bg-danger">'+value.charge+'</span>';
    }
    $('#datatablesSimple5').dataTable().fnAddData([
        //row,
        /*1*/value.id,
             value.enabled?'Oui':'Non',
             value.serial,
             value.name,
             value.username,
             status,
             value.version,
             keyfobModels   .hasOwnProperty(value.model)?keyfobModels[value.model]:'',
             value.abnormal? 'Oui':'Non',
             "<a id='edit5' class='edit' title='Modifier' data-toggle='tooltip'><i class='fa-solid fa-pen-to-square'></i></a>",
             value.subsys,
             value.suppsys,
             value.SelKeyList,
             value.CombKeyList,
             data.users

    ]);
    });
}
// Edit row on edit button click
var tab;
var rowIndex ;
var data;
$(document).on("click", "#edit5", function(){
    tab=$(this);
    rowIndex = $(this).closest('tr').index();
    data = simpleTable5.columns([10,11,12,13,14]).data();
    document.getElementById('keyfobp1').value =$(this).parents("tr").find('td:nth-child(1)').text();
    document.getElementById('keyfobp6').value =$(this).parents("tr").find('td:nth-child(3)').text();
    $(this).parents("tr").find('td:nth-child(2)').text()=='Oui'?$("#keyfobp2").prop("checked", true):$("#keyfobp2").prop("checked", false);
    document.getElementById('keyfobp3').value =$(this).parents("tr").find('td:nth-child(4)').text();
    //document.getElementById('keyfobp4').value =$(this).parents("tr").find('td:nth-child(5)').text();
    var user=$(this).parents("tr").find('td:nth-child(5)').text();
    var users=data[4][rowIndex];
    var select=$('#keyfobp4');
    select.empty();
    for(const key in users){
        if(users.hasOwnProperty(key)){
            var option = $('<option></option>');
            option.text(users[key]); 
            option.val(users[key]);
            select.append(option);
        }
    }
    document.getElementById('keyfobp4').value=user;
    var ul = $('#keyfobp5'); // Get the UL element
    ul.empty(); // Remove any existing LI elements

    var support =data[1][rowIndex];
    var subsys =data[0][rowIndex];

    for (var i = 0; i < support.length; i++) {
        var isChecked = subsys.includes(support[i]); // Check if the current support value is in the subsys array
    
        var li = $('<li>'); // Create a new LI element
        var label = $('<label>'); // Create a new label element
        var input = $('<input>').attr({
        type: 'checkbox',
        name: 'keyfobp5[]',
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
    $("#keyfobp7 tbody").empty();
    $.each(data[2][rowIndex], function (index, value) {
        var row = '<tr>' +
        '<td>'+index+'</td>' +
        '<td>'+value+'</td>' +
        '</tr>';
        $("#keyfobp7 tbody").append(row);
    });
    $.each(data[3][rowIndex], function (index, value) {
        var row = '<tr>' +
        '<td>'+index+'</td>' +
        '<td>'+value+'</td>' +
        '</tr>';
        $("#keyfobp7 tbody").append(row);
    });
    openModal5();
});
function openModal5() {
    document.getElementById("backdrop5").style.display = "block"
    document.getElementById("exampleModal5").style.display = "block"
    document.getElementById("exampleModal5").classList.add("show");
    const closeButton = document.querySelector('#exampleModal5 .btn-close');
    const modal = new bootstrap.Modal(document.querySelector('#exampleModal5'));

    closeButton.addEventListener('click', function() {
    closeModal5();
    });
}
function closeModal5() {
    document.getElementById("backdrop5").style.display = "none"
    document.getElementById("exampleModal5").style.display = "none"
    document.getElementById("exampleModal5").classList.remove("show");
}
$("#cancelBtn5").click(function(){
    closeModal5();
});
$("#saveBtn5").click(function(){
    var param={
    serial:serial5,
    id:document.getElementById('keyfobp1').value,
    enabled:document.getElementById('keyfobp2').checked,
    name:document.getElementById('keyfobp3').value,
    username:document.getElementById('keyfobp4').value,
    seq:document.getElementById('keyfobp6').value
    }
    var checkedIds = [];
    var checkboxes = $('#keyfobp5 input[type=checkbox]');
    checkboxes.each(function() {
    if (this.checked) {
        checkedIds.push(this.id);
    }
    });
    param["subsys"]=checkedIds;
    $.ajax({
    url: "/update-keyfob",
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
    tab.parents("tr").find('td:nth-child(2)').text(param["enabled"]?"Yes":"No");
    tab.parents("tr").find('td:nth-child(4)').text(param["name"]);
    tab.parents("tr").find('td:nth-child(5)').text(param["username"]);
    const arrOfNum = checkedIds.map(str => {
        return parseInt(str, 10);
    });
    simpleTable5.cell(rowIndex,6).data(arrOfNum);
    // Redraw the table
    simpleTable5.draw();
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
    } else {
    alert("Error: " + error);
    }
    },
    complete: function () {
        closeModal5();
    }
    });
});