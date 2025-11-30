/*!
    * Start Bootstrap - SB Admin v7.0.5 (https://startbootstrap.com/template/sb-admin)
    * Copyright 2013-2022 Start Bootstrap
    * Licensed under MIT (https://github.com/StartBootstrap/startbootstrap-sb-admin/blob/master/LICENSE)
    */
    // 
// Scripts
// 

window.addEventListener('DOMContentLoaded', event => {

    // Toggle the side navigation
    const sidebarToggle = document.body.querySelector('#sidebarToggle');
    if (sidebarToggle) {
        // Uncomment Below to persist sidebar toggle between refreshes
        // if (localStorage.getItem('sb|sidebar-toggle') === 'true') {
        //     document.body.classList.toggle('sb-sidenav-toggled');
        // }
        sidebarToggle.addEventListener('click', event => {
            event.preventDefault();
            document.body.classList.toggle('sb-sidenav-toggled');
            localStorage.setItem('sb|sidebar-toggle', document.body.classList.contains('sb-sidenav-toggled'));
        });
    }

});
$(document).ready(function () {
    $("#logout-form").submit(function (event) {
        event.preventDefault();
        Swal.fire({
        title: 'Logout?',

        icon: 'warning',
        showCancelButton: true,
        cancelButtonText: 'Annuler',
        confirmButtonColor: '#3085d6',
        cancelButtonColor: '#d33',
        confirmButtonText: 'Oui!'
        }).then((result) => {
        if (result.isConfirmed) { 
            $.ajax({
            url: "/logout",
            type: "POST",
            success: function () {
                top.location.href = '/';
                
            },
            error: function(xhr, status, error) {
                if(status==401)
                top.location.href = '/401';
            
        }});
        }
    })
        
    });
    /*$.get("/static/html/nav.html", function(data) {
        $("#nav-placeholder").html(data);
      });
    $.get("/static/html/side-nav.html", function(data) {
        $("#layoutSidenav_nav").html(data);
      });*/
});
