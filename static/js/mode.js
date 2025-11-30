// Get the input field and search button elements
const input3 = document.getElementById('serial4');
const button3 = document.getElementById('search4');
const enter = document.getElementById("enter");
const exit = document.getElementById("exit");
const span=document.getElementById("mode");
//Search
// Add an input event listener to the input field
button3.setAttribute('disabled', '');
input3.addEventListener('input', function(event) {
    // Check if the value matches the specified pattern
    const isValid = event.target.validity.valid;
  
    // Toggle the invalid feedback and button disabled state
    if (isValid) {
      input3.classList.remove('is-invalid');
      button3.removeAttribute('disabled');
    } else {
      input3.classList.add('is-invalid');
      button3.setAttribute('disabled', '');
    }
});
document.addEventListener('click', function(event) {
    // Check if the target of the event is the input field or any of its descendants
    const isInput = event.target === input3 || input3.contains(event.target);
  
    // If the target is the input field or any of its descendants, do nothing, otherwise, remove the is-invalid class
    if (!isInput) {
      input3.classList.remove('is-invalid');
    }
});
$(".form4").hide();
//enter reg mode
enter.addEventListener("click", () => {
    console.log("enter")
    var data={};
    data["mode"]="enter";
    data["serial"]=serial3;
    $.ajax({
    url: "/update-sys-reg?exit",
    type: "POST",
    dataType: "json",
    contentType: "application/json",
    data: JSON.stringify(data),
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
              span.textContent = "activé";
            enter.style.display = "none";
            exit.style.display = "block"
        }
        else{
           
          Swal.fire({
            title: response.resp,
            //text: 'Do you want to continue',
            icon: 'error',
            confirmButtonText: 'Ok'
            })
            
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
            title:  xhr.responseText,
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
//enter reg mode
exit.addEventListener("click", () => {
  
    var data={};
    data["mode"]="exit";
    data["serial"]=serial3;
    $.ajax({
    url: "/update-sys-reg?exit",
    type: "POST",
    dataType: "json",
    contentType: "application/json",
    data: JSON.stringify(data),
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
              span.textContent = "désactivé";
            enter.style.display = "block";
            exit.style.display = "none";
        }
        else{
           
          Swal.fire({
            title: response.resp,
            //text: 'Do you want to continue',
            icon: 'error',
            confirmButtonText: 'Ok'
            })
            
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
            title:  xhr.responseText,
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
var serial3="";
$("#search4").click(function(){

    $(".form4").hide();
    $(this).attr("disabled", "disabled");
    var device={serial:$("#serial4").val()};
    //console.log($("#serial2").val());
    $.ajax({
    url: "/sys-reg",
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
          $(".form4").show();
          if (response.mode=="enter") {
            span.textContent = "activé";
            enter.style.display = "none";
            exit.style.display = "block";
          } else {
            span.textContent = "désactivé";
            enter.style.display = "block";
            exit.style.display = "none";
          }
          $("#search4").removeAttr("disabled");
          serial3=$("#serial4").val();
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

    $("#search4").removeAttr("disabled");
});