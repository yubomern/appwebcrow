$(document).ready(function(){
    ///ROLE ADMIN CLIENT
    var role = document.getElementById("myRole").textContent;
    $('.sub_chk').prop('checked', false); // uncheck all sub checkboxes
    $('#master').prop('checked', false); // uncheck the master checkbox

    var shouldRefreshData = true;
    function refreshData() {
        if (shouldRefreshData) {
        // Store the state of the checkboxes and scroll position
        checkedIds = $('.sub_chk:checked').map(function() { return $(this).data('id'); }).get();
        scrollPos = $(window).scrollTop();
        var scrollPos1 = $('.dataTables_scrollBody').scrollLeft();
        isMasterChecked = $('#master').prop('checked');
        $.getJSON('/all-device-refresh', function(device) {
            // clear the table body
           $('#datatablesSimple').DataTable().clear().draw();

            // populate the table with the new data
           $.each(device, function(index, device) {
                let newRow = [
                //role<3? '<input type="checkbox" class="form-check-input sub_chk" data-id="' + device.serial + '">':'',
                device.add,
                device.serial,
                device.name,
                device.ip,
                device.id,
                device.pass,
                device.ver,
                '<div id="status">' +
                    '<div class="indicator ' + device.status + '"></div>' +
                    '<div class="message">' + device.status + '</div>' +
                '</div>'+
                '<a class="' + device.status + '" href="/partition-status?serial='+device.serial+'" title="Partitions" data-toggle="tooltip"><i class="material-icons">dashboard</i></a>'+
                '<a class="' + device.status + '" href="/zones?serial='+device.serial+'" title="Zones" data-toggle="tooltip"><i class="material-icons">layers</i></a>'+
                '<a class="' + device.status + '" href="/ext-status?serial='+device.serial+'" title="État" data-toggle="tooltip"><i class="material-icons">info</i></a>',
                device.up,
                device.down,
                role<4?device.client:'',
                device.arming,
                role<4?device.reg:'',
                device.ftp,
                device.zone>-1?device.zone:'',
                device.sip,
                role<3?'<a class="edit" title="Configuration de base" data-toggle="tooltip"><i class="material-icons">&#xE254;</i></a>' +
                '<a class="' + device.status + ' edit1" title="Nom de l\'appareil" data-toggle="tooltip"><i class="material-icons">edit_note</i></a>':''
                /*'<a class="delete" title="Supprimer" data-toggle="tooltip"><i class="material-icons">&#xE872;</i></a>'*/
                
            ];  
                $('#datatablesSimple').DataTable().row.add(newRow);
            });
            // redraw the table to show the new data
            $('#datatablesSimple').DataTable().draw();
            // restore the state of the checkboxes and scroll position
            $('.sub_chk').each(function() {
                const id = $(this).data('id');
                $(this).prop('checked', checkedIds.includes(id));
            })
            $('#master').prop('checked', isMasterChecked);
            $(window).scrollTop(scrollPos);
            $('.dataTables_scrollBody').scrollLeft(scrollPos1);
           
        
        });
    }
    }
    /*validation*/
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
    /*validation*/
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
    })
    /*validation*/
    var forms2 = document.querySelectorAll('.needs-validation2')
    // Loop over them and prevent submission
    Array.prototype.slice.call(forms2)
      .forEach(function (form) {
        form.addEventListener('submit', function (event) {
          if (!form.checkValidity()) {
            event.preventDefault()
            event.stopPropagation()
          }else{
            event.preventDefault(); // prevent the form from submitting
            saveInfo2();
            closeModal2();
            return;
          }
  
          form.classList.add('was-validated')
        }, false)
    })
    /**update isup reg */
    var tab;
    var serial;
    $(document).on("click", ".edit", function(){
        shouldRefreshData=false;
        tab=$(this);
        serial=$(this).parents("tr").find("td:nth-child(2)").text();
        document.getElementById('serial1').value=$(this).parents("tr").find("td:nth-child(2)").text();
        document.getElementById('id').value =$(this).parents("tr").find('td:nth-child(5)').text();
        document.getElementById('pass').value = $(this).parents("tr").find('td:nth-child(6)').text();
        document.getElementById('client').value = $(this).parents("tr").find('td:nth-child(11)').text();
        
        document.getElementById('ftp').value = $(this).parents("tr").find('td:nth-child(14)').text();
        openModal();

    });
    function openModal() {
        document.getElementById("backdrop").style.display = "block"
        document.getElementById("exampleModal").style.display = "block"
        document.getElementById("exampleModal").classList.add("show");
        const selectElement = document.getElementById('type');
        const id = document.getElementById('id');
        const pass = document.getElementById('pass');
        const client = document.getElementById('client');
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
        });
    }
    function saveInfo() {
        const id= document.getElementById('id').value;
        const pass = document.getElementById('pass').value;
        const client = document.getElementById('client').value;
        const ftp = document.getElementById('ftp').value;
        var device={
            serial: serial,
            id: id,
            pass: pass,
            client:client,
            ftp:ftp
        }
        $.ajax({
        url: "/update-device",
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
            if(response.status==3){
                Swal.fire({
                    title: 'Code Client introuvable',
                    text: 'Choisissez un code existant ou laissez-le vide pour les appareils en stock',
                    icon: 'warning',
                    confirmButtonText: 'Ok'
                }) 
            }
            else{
            setTimeout(function() {
                shouldRefreshData=true;
            }, 15000);
            // Try to parse the response as JSON
            var data = JSON.parse(JSON.stringify(response));
            var index = tab.closest("tr").index();
            /*$('#datatablesSimple').DataTable().cell({row:index, column:4}).data(id);
            $('#datatablesSimple').DataTable().cell({row:index, column:5}).data(pass);
            $('#datatablesSimple').DataTable().cell({row:index, column:10}).data(client);*/
            tab.parents("tr").find('td:nth-child(5)').text(device['id']);
            tab.parents("tr").find('td:nth-child(6)').text(device['pass']);
            tab.parents("tr").find('td:nth-child(11)').text(device['client']);
            tab.parents("tr").find('td:nth-child(14)').text(device['ftp']);
            if(client=="") tab.parents("tr").find('td:nth-child(13)').text("En Stock");
            else tab.parents("tr").find('td:nth-child(13)').text("En Service");
            Swal.fire({
                //title: 'Good Job!',
                //text: 'Do you want to continue',
                icon: 'success',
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
                title: 'Compte FTP Existe',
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
        //shouldRefreshData=true;
    }
    /*$("#saveBtn").click(function(){
        saveInfo();
        closeModal()
        });*/
    $("#cancelBtn").click(function(){
    closeModal();
    });
    /***Update name*********************************************** */
    $(document).on("click", ".edit1", function(){
        shouldRefreshData=false;
        tab=$(this);
        serial=$(this).parents("tr").find("td:nth-child(2)").text();
        document.getElementById('serial2').value =$(this).parents("tr").find("td:nth-child(2)").text();
        document.getElementById('name').value =$(this).parents("tr").find('td:nth-child(3)').text();
        openModal1();

    });
    function openModal1() {
        document.getElementById("backdrop1").style.display = "block"
        document.getElementById("exampleModal1").style.display = "block"
        document.getElementById("exampleModal1").classList.add("show");
        const id = document.getElementById('name');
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
        Array.prototype.slice.call(forms1)
        .forEach(function (form) {
        form.classList.remove('was-validated')
        })
        
    }
    function saveInfo1() {
        const name= document.getElementById('name').value;
        var device={
            serial: serial,
            name: name
        }
        
        $.ajax({
            url: "/update-device-name",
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
                var data = JSON.parse(JSON.stringify(response));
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
                    tab.parents("tr").find('td:nth-child(3)').text(device['name']);
                    /*setTimeout(function() {
                        shouldRefreshData=true;
                    }, 15000);*/
                    //var index = tab.closest("tr").index();
                    //$('#datatablesSimple').DataTable().cell({row:index, column:2}).data(device.name);
                    Swal.fire({
                    //title: 'Good Job!',
                    //text: 'Do you want to continue',
                    icon: 'success',
                    confirmButtonText: 'Ok'
                    })
                   
                }
                else{
                    Swal.fire({
                        title: response.resp,
                        //text: 'Do you want to continue',
                        icon: 'error',
                        confirmButtonText: 'Ok'
                    })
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
               
            }
            });
            //shouldRefreshData=true;
    }
    /*$("#saveBtn1").click(function(){
        saveInfo1();
        closeModal1()
        });*/
    $("#cancelBtn1").click(function(){
    closeModal1();
    });
    /*********ADD device ***************** */
    var table;

    $(".add-new").click(function(){
        document.getElementById('serial').value="";
        document.getElementById('id1').value="";
        document.getElementById('pass1').value="";
        document.getElementById('client1').value="";
        document.getElementById('ftp1').value="";
        table=$("table");
        openModal2();
    });
    function openModal2() {
        document.getElementById("backdrop2").style.display = "block"
        document.getElementById("exampleModal2").style.display = "block"
        document.getElementById("exampleModal2").classList.add("show");
        const closeButton = document.querySelector('#exampleModal2 .btn-close');
        const modal = new bootstrap.Modal(document.querySelector('#exampleModal2'));
        
        closeButton.addEventListener('click', function() {
        closeModal2();
        });
        
        }
    function closeModal2() {
        document.getElementById("backdrop2").style.display = "none"
        document.getElementById("exampleModal2").style.display = "none"
        document.getElementById("exampleModal2").classList.remove("show");
        Array.prototype.slice.call(forms2)
        .forEach(function (form) {
        form.classList.remove('was-validated')
        })
    }
    function saveInfo2() {
        const serial= document.getElementById('serial').value;
        const id= document.getElementById('id1').value;
        const pass= document.getElementById('pass1').value;
        const client= document.getElementById('client1').value;
        const ftp= document.getElementById('ftp1').value;
        var device={
            serial:serial,
            id: id,
            pass: pass,
            client: client,
            ftp:ftp
        }
        var current=$(this);
        shouldRefreshData=false;
        $.ajax({
            url: "/add-device",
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
                            title: 'L\'appareil existe déjà',
                            //text: 'Do you want to continue',
                            icon: 'warning',
                            confirmButtonText: 'Ok'
                        }) 
                    }
                    else if(response.status==3){
                        Swal.fire({
                            title: 'Code Client introuvable',
                            text: 'Choisissez un code existant ou laissez-le vide pour les appareils en stock',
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
                            '<input type="checkbox" class="form-check-input sub_chk" data-id="'+serial+'">',
                            serial,
                            "",
                            "",
                            id,
                            pass,
                            "",
                            '<div id="status"><div class="indicator offline"></div><div class="message">offline</div></div>',
                            "",
                            "",
                            client,
                            "",
                            client==""?"En Stock":"En Service",
                            ftp,
                            '',
                            '<div><a class="edit" title="Modifier" data-toggle="tooltip"><i class="material-icons">edit</i></a><a class="delete" title="Supprimer" data-toggle="tooltip"><i class="material-icons">delete</i></a></div>'
    
                        ];  
                        $("#datatablesSimple").DataTable().row.add(newRows).draw();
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
                    title: 'Compte FTP Existe',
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
        shouldRefreshData=true;
        
    }
    /*$("#saveBtn2").click(function(){
        saveInfo2();
        closeModal2()
        });*/
    $("#cancelBtn2").click(function(){
    closeModal2();
    });
    // Delete row on delete button click
    $(document).on("click", ".delete", function(){
        var index = $(this).closest("tr").index();
        var device={
        serial:$(this).parents("tr").find("td:nth-child(3)").text()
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
            url: "/delete-device",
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
                //'Deleted!',
                //'Device has been deleted.',
                'success'
                )
                $("#datatablesSimple").DataTable().row(index).remove().draw();
                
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
            shouldRefreshData=true;    
        }
        
        })
        
    });
    /***Delete all******** */
    ///////////////check box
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
    $(".delete_all").click(function(){
        var devices={device:[]}  ;
        $(".sub_chk:checked").each(function() {  
          devices.device.push({serial:$(this).attr('data-id')});
        });
        if(devices.device.length===0)  
        {  
            Swal.fire({
                title: 'Veuillez sélectionner un appareil',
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
                shouldRefreshData=false;
                $.ajax({
                url: "/delete-devices",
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
                    console.log(data);
                    
                    //console.log($(this).parents("tr").find("td:nth-child(1)").text());
                    Swal.fire(
                    //'Deleted!',
                    //'Device has been deleted.',
                    'success'
                    )
                    $(".sub_chk:checked").each(function() {
                        var index = $(this).closest("tr").index(); // Get the index of the checked row
                        $("#datatablesSimple").DataTable().row(index).remove(); // Remove the row from the DataTable
                        $("#datatablesSimple").DataTable().draw();   
                    });
                      
                      $("#datatablesSimple").DataTable().draw(); 
                    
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
                shouldRefreshData=true;  
            }
                
            })
        }  
    });
   setInterval(refreshData, 15000);
});
