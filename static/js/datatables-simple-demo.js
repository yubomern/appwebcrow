window.addEventListener('DOMContentLoaded', event => {
    // Simple-DataTables
    // https://github.com/fiduswriter/Simple-DataTables/wiki

    const datatablesSimple = document.getElementById('datatablesSimple');
    var role=document.getElementById("myRole").textContent;
    if (datatablesSimple) {
        var t = $('#datatablesSimple').DataTable({
        
            scrollX: true,
            order: [],
            autoWidth: false,
            responsive: true,
            columnDefs: [ { orderable: false, targets: [1,2,3,4,5,6,10,11,12,13,14,15,16]}],
            language: {
                url: 'https://cdn.datatables.net/plug-ins/1.13.7/i18n/fr-FR.json',
            },
            

        });
        if (role==1)
            t.columns(16).visible(false);
        
    
    }
    const datatablesSimple1 = document.getElementById('datatablesSimple1');
   // console.log(datatablesSimple);
    if (datatablesSimple1) {
        var t = $('#datatablesSimple1').DataTable({
        
            scrollX: true,
            destroy: true,
            order: [],
            autoWidth: false,
            columnDefs: [ { orderable: false, targets: [1,2,3,4,5,6]}],
            responsive: true,
            language: {
                url: 'https://cdn.datatables.net/plug-ins/1.13.7/i18n/fr-FR.json',
            },

        });
        if (role==1) 
            t.columns([6]).visible(false);
    }
    //user gui table
    const datatablesSimple2 = document.getElementById('datatablesSimple2');
   // console.log(datatablesSimple);
    if (datatablesSimple2) {
        var t = $('#datatablesSimple2').DataTable({
        
            scrollX: true,
            destroy: true,
            order: [],
            autoWidth: false,
            language: {
                url: 'https://cdn.datatables.net/plug-ins/1.13.7/i18n/fr-FR.json',
            },
            //columnDefs: [ { orderable: false, targets: [1,2,3,4,5,6,7,8]}],
        

        });
    }
    //logs
    const datatablesSimple3 = document.getElementById('datatablesSimple3');
   // console.log(datatablesSimple);
    if (datatablesSimple3) {
        var t = $('#datatablesSimple3').DataTable({
        
            scrollX: true,
            destroy: true,
            order: [],
            autoWidth: false,
            language: {
                url: 'https://cdn.datatables.net/plug-ins/1.13.7/i18n/fr-FR.json',
            },
            //columnDefs: [ { orderable: false, targets: [1,2,3,4,5,6,7,8]}],
           // responsive: true,

        });
    }
    //////
    const datatablesSimple4 = document.getElementById('datatablesSimple4');

    if (datatablesSimple4) {
        var t = $('#datatablesSimple4').DataTable({
        
            scrollX: true,
            order: [],
            autoWidth: false,
            responsive: true,
            language: {
                url: 'https://cdn.datatables.net/plug-ins/1.13.7/i18n/fr-FR.json',
            },
        });
        
    }
});
