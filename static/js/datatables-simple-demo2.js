
window.addEventListener('DOMContentLoaded', event => {
    // Simple-DataTables
    // https://github.com/fiduswriter/Simple-DataTables/wiki

    const datatablesSimple = document.getElementById('datatablesSimple');
   // console.log(datatablesSimple);
    if (datatablesSimple) {
        var t = $('#datatablesSimple').DataTable({
        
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
        t.columns([8,9,10,11,12,13,14,15,16,17,18,19,20]).visible(false);
    }
    const datatablesSimple1 = document.getElementById('datatablesSimple1');
    if (datatablesSimple1) {
        var t1 = $('#datatablesSimple1').DataTable({
        
            paging: false,
            ordering: false,
            info: false,
            searching: false,
            destroy: true,
            autoWidth: false,
            language: {
                url: 'https://cdn.datatables.net/plug-ins/1.13.7/i18n/fr-FR.json',
            },
            //scrollX: true
        });
        t1.columns([12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29]).visible(false);
    }
    const datatablesSimple2 = document.getElementById('datatablesSimple2');
    if (datatablesSimple2) {
        var t2 = $('#datatablesSimple2').DataTable({
        
            paging: false,
            ordering: false,
            info: false,
            searching: false,
            destroy: true,
            autoWidth: false,
            language: {
                url: 'https://cdn.datatables.net/plug-ins/1.13.7/i18n/fr-FR.json',
            },
            //scrollX: true
        });
        t2.columns([6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42]).visible(false);
    }
    const datatablesSimple3 = document.getElementById('datatablesSimple3');
    if (datatablesSimple3) {
        var t3 = $('#datatablesSimple3').DataTable({
        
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
    t3.columns([13,14,15,16,17,18,19,20,21]).visible(false);
    }
    const datatablesSimple7 = document.getElementById('datatablesSimple7');
    if (datatablesSimple7) {
        var t7 = $('#datatablesSimple7').DataTable({
        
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
     //   t7.columns([]).visible(false);
        t7.columns([7]).visible(false);
       
    }
    ///////////////
    const datatablesSimple6 = document.getElementById('datatablesSimple6');
    if (datatablesSimple6) {
        var t6 = $('#datatablesSimple6').DataTable({
        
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
     //   t7.columns([]).visible(false);
         t6.columns([6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26]).visible(false);
       
    }
    ///////////////
    const datatablesSimple5 = document.getElementById('datatablesSimple5');
    if (datatablesSimple5) {
        var t5 = $('#datatablesSimple5').DataTable({
        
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
        t5.columns([10,11,12,13,14]).visible(false);
       
    }
});
