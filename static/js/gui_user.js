
/*checkbox*/
$('.sub_chk').prop('checked', false); // uncheck all sub checkboxes
$('#master').prop('checked', false); // uncheck the master checkbox
$(document).on('click', '.sub_chk', function() {
    // check if all sub checkboxes are checked
    var allChecked = $('.sub_chk:checked').length == $('.sub_chk').length;
    // update master checkbox accordingly
    $('#master').prop('checked', allChecked);
});
jQuery('#master').on('click', function(e) {
    if($(this).is(':checked',true))  
    {
        $(".sub_chk").prop('checked', true);  
    }  
    else  
    {  
        $(".sub_chk").prop('checked',false);  
    }  
});
/*validation add user*/
var forms = document.querySelectorAll('.needs-validation')
// Loop over them and prevent submission
Array.prototype.slice.call(forms)
  .forEach(function (form) {
    form.addEventListener('submit', function (event) {
      if (!form.checkValidity()) {
        event.preventDefault()
        event.stopPropagation()
      }else{
        event.preventDefault(); // prevent the form from submitting
        saveInfo();
        closeModal();
        return;
      }

      form.classList.add('was-validated')
    }, false)
})
/*validation edit user*/
var forms1 = document.querySelectorAll('.needs-validation1')
// Loop over them and prevent submission
Array.prototype.slice.call(forms1)
  .forEach(function (form) {
    form.addEventListener('submit', function (event) {
      if (!form.checkValidity()) {
        event.preventDefault()
        event.stopPropagation()
      }else{
        event.preventDefault(); // prevent the form from submitting
        saveInfo1();
        closeModal1();
        return;
      }

      form.classList.add('was-validated')
    }, false)
});
$('#show_password1').click(function() {
    var passwordField = $('#pass1');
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
    var passwordField = $('#pass');
    var passwordFieldType = passwordField.attr('type');
    if (passwordFieldType === 'password') {
    passwordField.attr('type', 'text');
    $(this).html('<i class="bi bi-eye-slash-fill"></i>');
    } else {
    passwordField.attr('type', 'password');
    $(this).html('<i class="bi bi-eye-fill"></i>');
    }
});
/*********ADD user gui ***************** */
var table;

$(".add-new").click(function(){
    document.getElementById('login').value="";
    document.getElementById('pass').value="";
    document.getElementById('name').value="";
    document.getElementById('last').value="";
    
    table=$("table");
    Array.prototype.slice.call(forms)
    .forEach(function (form) {
      form.classList.remove('was-validated')    
    });
    openModal();
});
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
    Array.prototype.slice.call(forms)
    .forEach(function (form) {
    form.classList.remove('was-validated')
    })
}
function saveInfo() {
    const login= document.getElementById('login').value;
    const pass= document.getElementById('pass').value;
    const name= document.getElementById('name').value;
    const last= document.getElementById('last').value;
    const type= document.getElementById('type').value;
    var device={
        login:login,
        pass: pass,
        name: name,
        last:last,
        type:type
    }
    var current=$(this);
    $.ajax({
        url: "/add-gui-user",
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
            // Try to parse the response as JSON
            var data = JSON.parse(JSON.stringify(response));
                if(response.status==1){
                    Swal.fire({
                        title: 'L\'identifiant existe déjà',
                        //text: 'Do you want to continue',
                        icon: 'warning',
                        closeOnClickOutside: false,
                        confirmButtonText: 'Ok'
                    }) 
                }
                else if(response.status==3){
                    Swal.fire({
                        title: 'Code Client introuvable',
                        //text: 'Choisissez un code existant ou laissez-le vide pour les appareils en stock',
                        icon: 'warning',
                        confirmButtonText: 'Ok'
                    }) 
                }
                else{
                Swal.fire({
                    //title: 'Good Job!',
                    //text: 'Do you want to continue',
                    icon: 'success',
                    confirmButtonText: 'Ok',
                   
                  }).then((result) => {
                    if (result.isConfirmed) {
                    //location.reload();
                    let newRows = [
                        '<input type="checkbox" class="sub_chk" data-id="'+login+'">',
                        login,
                        name,
                        last,
                        type==2?'<div id="accounttype" class="level2">\
                        Technicien confirmé </div>':
                        '<div id="accounttype" class="level3">\
                        Technicien normal</div>',
                        '<div id="status1">\
                        <div class="indicator Active"></div>\
                        <div class="message">Active</div>\
                        </div>',
            
                        '<div><a class="edit" title="Modifier" data-toggle="tooltip"><i class="material-icons">edit</i></a><a class="delete" title="Supprimer" data-toggle="tooltip"><i class="material-icons">delete</i></a></div>'

                    ];  
                    $("#datatablesSimple2").DataTable().row.add(newRows).draw();
                    }
                  });
                }
                
                // Handle the parsed JSON data
        } catch (e) {
            // Handle the case where the response body contains invalid JSON data
            console.error("Error parsing JSON response:", e);
        }
        },
        error: function(xhr, status, error) {Swal.close();
            current.parents("tr").remove();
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
                title: 'Error!',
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
/*$("#saveBtn2").click(function(){
    saveInfo2();
    closeModal2()
    });*/
$("#cancelBtn").click(function(){
closeModal();
});
/*********UPDATE user gui ***************** */
var tab;

$(".edit").click(function(){
    tab=$(this);
    document.getElementById('login1').value=$(this).parents("tr").find("td:nth-child(2)").text();
    document.getElementById('pass1').value="";
    document.getElementById('name1').value=$(this).parents("tr").find("td:nth-child(3)").text();
    document.getElementById('last1').value=$(this).parents("tr").find("td:nth-child(4)").text();
    $(this).parents("tr").find("td:nth-child(5)").text().includes("Technicien confirmé")?document.getElementById('type1').value=2:document.getElementById('type1').value=3;
    $(this).parents("tr").find("td:nth-child(6)").text().includes("Active")? $("#status").prop("checked", true):$("#status").prop("checked", false);
    
    Array.prototype.slice.call(forms1)
    .forEach(function (form) {
      form.classList.remove('was-validated')    
    });
    openModal1();
});
function openModal1() {
    document.getElementById("backdrop1").style.display = "block"
    document.getElementById("exampleModal1").style.display = "block"
    document.getElementById("exampleModal1").classList.add("show");
    const closeButton = document.querySelector('#exampleModal1 .btn-close');
    const modal = new bootstrap.Modal(document.querySelector('#exampleModal1'));
    
    closeButton.addEventListener('click', function() {
    closeModal1();
    });
    
    }
function closeModal1() {
    document.getElementById("backdrop1").style.display = "none"
    document.getElementById("exampleModal1").style.display = "none"
    document.getElementById("exampleModal1").classList.remove("show");
    Array.prototype.slice.call(forms)
    .forEach(function (form) {
    form.classList.remove('was-validated')
    })
}
function saveInfo1() {
    const login= document.getElementById('login1').value;
    const pass= document.getElementById('pass1').value;
    const name= document.getElementById('name1').value;
    const last= document.getElementById('last1').value;
    const type= document.getElementById('type1').value;
    const status= document.getElementById('status').checked;
    var device={
        login:login,
        pass: pass,
        name: name,
        last:last,
        type:type,
        status:status
    }
    var current=$(this);
    $.ajax({
        url: "/update-gui-user",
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
            // Try to parse the response as JSON
            var data = JSON.parse(JSON.stringify(response));
                if(response.status==1){
                    
                Swal.fire({
                    //title: 'Good Job!',
                    //text: 'Do you want to continue',
                    icon: 'success',
                    confirmButtonText: 'Ok',
                
                  }).then((result) => {
                    if (result.isConfirmed) {
                        tab.parents("tr").find('td:nth-child(3)').text(name);
                        tab.parents("tr").find('td:nth-child(4)').text(last);
                        type==2?tab.parents("tr").find('td:nth-child(5)').html('<div id="accounttype" class="level2">\
                        Technicien confirmé </div>'):tab.parents("tr").find('td:nth-child(5)').html('<div id="accounttype" class="level3">\
                        Technicien normal</div>');
                        status?tab.parents("tr").find('td:nth-child(6)').html('<div id="status1">\
                        <div class="indicator Active"></div>\
                        <div class="message">Active</div>\
                        </div>'):tab.parents("tr").find('td:nth-child(6)').html('<div id="status1">\
                        <div class="indicator Désactive"></div>\
                        <div class="message">Désactive</div>\
                        </div>');
                    }
                  });
                }
                
                // Handle the parsed JSON data
        } catch (e) {
            // Handle the case where the response body contains invalid JSON data
            console.error("Error parsing JSON response:", e);
        }
        },
        error: function(xhr, status, error) {Swal.close();
            current.parents("tr").remove();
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
                title: 'Error',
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
/*$("#saveBtn2").click(function(){
    saveInfo2();
    closeModal2()
    });*/
$("#cancelBtn1").click(function(){
closeModal1();
});
/**Multi delete */
$(".delete_all").click(function(){
    var devices={user:[]}  ;
    $(".sub_chk:checked").each(function() {  
      devices.user.push({login:$(this).attr('data-id')});
    });
    if(devices.user.length===0)  
    {  
        Swal.fire({
            title: 'Veuillez sélectionner un utilisateur',
            //text: 'Do you want to continue',
            icon: 'warning',
            confirmButtonText: 'Ok'
            }) 
    }  
    else { 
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

            $.ajax({
            url: "/delete-gui-users",
            type: "POST",
            dataType: "json",
            contentType: "application/json",
            data: JSON.stringify(devices),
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
                //console.log(data);
                
                //console.log($(this).parents("tr").find("td:nth-child(1)").text());
                Swal.fire(
                'success'
                )
                $(".sub_chk:checked").each(function() {
                    var index = $(this).closest("tr").index(); // Get the index of the checked row
                    $("#datatablesSimple2").DataTable().row(index).remove(); // Remove the row from the DataTable
                    $("#datatablesSimple2").DataTable().draw();   
                });
                  
                  $("#datatablesSimple2").DataTable().draw(); 
                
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
    }  
});
$(document).on("click", ".delete", function(){
    var index = $(this).closest("tr").index();
    var deleteButton = $(this); 
    var users={user:[]}  ;
    users.user.push({login:$(this).parents("tr").find("td:nth-child(2)").text()}); 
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

        $.ajax({
        url: "/delete-gui-users",
        type: "POST",
        dataType: "json",
        contentType: "application/json",
        data: JSON.stringify(users),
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
            //console.log(data);
            
            //console.log($(this).parents("tr").find("td:nth-child(1)").text());
            Swal.fire(
            'success'
            )
            $("#datatablesSimple2").DataTable().row(index).remove().draw();
            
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