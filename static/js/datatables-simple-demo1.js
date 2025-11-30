
window.addEventListener('DOMContentLoaded', event => {
    // Simple-DataTables
    // https://github.com/fiduswriter/Simple-DataTables/wiki
    var role=document.getElementById("myRole").textContent;
    const datatablesSimple = document.getElementById('datatablesSimple');
   // console.log(datatablesSimple);
    if (datatablesSimple) {
        var t = $('#datatablesSimple').DataTable({
        
            paging: false,
            ordering: false,
            info: false,
            searching: false,
            destroy: true,
            language: {
                url: 'https://cdn.datatables.net/plug-ins/1.13.7/i18n/fr-FR.json',
            },
        });
    }
    const datatablesSimplee = document.getElementById('datatablesSimplee');
   // console.log(datatablesSimple);
    if (datatablesSimplee) {
        var t = $('#datatablesSimplee').DataTable({
        
            paging: false,
            ordering: false,
            info: false,
            searching: false,
            destroy: true,
            scrollX: true,
            autoWidth: false,
            language: {
                url: 'https://cdn.datatables.net/plug-ins/1.13.7/i18n/fr-FR.json',
            },
            
            
        });
        if (role==2) 
            t.columns([0]).visible(false);
    }
    const datatablesSimple1 = document.getElementById('datatablesSimple1');
    if (datatablesSimple1) {
        var t1 = $('#datatablesSimple1').DataTable({
        
            paging: false,
            ordering: false,
            info: false,
            searching: false,
            destroy: true,
            language: {
                url: 'https://cdn.datatables.net/plug-ins/1.13.7/i18n/fr-FR.json',
            },
            //scrollX: true
        });
    }
    const datatablesSimple2 = document.getElementById('datatablesSimple2');
    if (datatablesSimple2) {
        var t2 = $('#datatablesSimple2').DataTable({
        
            paging: false,
            ordering: false,
            info: false,
            searching: false,
            destroy: true,
            language: {
                url: 'https://cdn.datatables.net/plug-ins/1.13.7/i18n/fr-FR.json',
            },
            //scrollX: true
        });
    }
    const datatablesSimple3 = document.getElementById('datatablesSimple3');
    if (datatablesSimple3) {
        new simpleDatatables.DataTable(datatablesSimple3,{searchable: false,paging: false});
    }
    ///$
    const datatablesSimple6 = document.getElementById('datatablesSimple6');
   // console.log(datatablesSimple);
    if (datatablesSimple6) {
        var t = $('#datatablesSimple6').DataTable({
        
            paging: false,
            ordering: false,
            info: false,
            searching: false,
            destroy: true,
            language: {
                url: 'https://cdn.datatables.net/plug-ins/1.13.7/i18n/fr-FR.json',
            },

        });
    }
    const datatablesSimple10 = document.getElementById('datatablesSimple10');
   // console.log(datatablesSimple);
    if (datatablesSimple10) {
        var t = $('#datatablesSimple10').DataTable({
        
            paging: false,
            ordering: false,
            info: false,
            searching: false,
            destroy: true,

            language: {
                url: 'https://cdn.datatables.net/plug-ins/1.13.7/i18n/fr-FR.json',
            },

        });
    }
    
    ////
    const datatablesSimple11 = document.getElementById('datatablesSimple11');
   // console.log(datatablesSimple);
    if (datatablesSimple11) {
        var t = $('#datatablesSimple11').DataTable({
        
            paging: false,
            ordering: false,
            info: false,
            searching: false,
            destroy: true,
            language: {
                url: 'https://cdn.datatables.net/plug-ins/1.13.7/i18n/fr-FR.json',
            },

        });
        t.columns([8,9,10,11,12,13,14,15,16,17,18,19]).visible(false);
    }
    const datatablesSimplea = document.getElementById('datatablesSimplea');
   // console.log(datatablesSimple);
    if (datatablesSimplea) {
        var t = $('#datatablesSimplea').DataTable({
        
            paging: false,
            ordering: false,
            info: false,
            searching: false,
            destroy: true,
            autoWidth: false,
            language: {
                url: 'https://cdn.datatables.net/plug-ins/1.13.7/i18n/fr-FR.json',
            },

        });
    }
    /////
    const datatablesSimpleb = document.getElementById('datatablesSimpleb');
   // console.log(datatablesSimple);
    if (datatablesSimpleb) {
        var t = $('#datatablesSimpleb').DataTable({
        
            paging: false,
            ordering: false,
            info: false,
            searching: false,
            destroy: true,
            autoWidth: false,
            language: {
                url: 'https://cdn.datatables.net/plug-ins/1.13.7/i18n/fr-FR.json',
            },

        });
    }
});
