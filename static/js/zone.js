// Get the input field and search button elements
const input = document.getElementById('serial1');
const button = document.getElementById('search1');
const inputZone = document.getElementById('zoneSerial');
const buttonZone = document.getElementById('saveBtnZone');
var addZone = $('.add-zone');
button.setAttribute('disabled', '');
///Serial REQ
function getParameterByName(name, url) {
    if (!url) url = window.location.href;
    name = name.replace(/[\[\]]/g, '\\$&');
    var regex = new RegExp('[?&]' + name + '(=([^&#]*)|&|#|$)'),
        results = regex.exec(url);
    if (!results) return null;
    if (!results[2]) return '';
    return decodeURIComponent(results[2].replace(/\+/g, ' '));
}
var serialReq=getParameterByName('serial');
if(serialReq){
    input.value=serialReq;
    button.removeAttribute('disabled');
    getZones();
}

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
buttonZone.setAttribute('disabled', '');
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
 });
function zoneType(){
    const zone=document.getElementById('zonep3').value;
    var options=[];
    if (zone=="Instant")
        options=["awayBypass",
        "chime",
        "silent",
        "doubleKnock",
        "crossZoneCfg",
        "armNoBypass"];
    else if (zone=="Delay")
        options=["delayTime",
        "awayBypass",
        "chime",
        "silent",
        "crossZoneCfg",
        "reportSendDelay",
        "finalDoorExit"];
    else if (zone=="Follow")
        options=["awayBypass",
        "chime",
        "silent"];
    else if (zone=="24h")
        options=["doubleKnock",
        "silent",
        "crossZoneCfg"];
    else if (zone=="Emergency" || zone=="Fire" || zone=="Gas" || zone=="Medical")
    options=["silent"];
    else if (zone=="Timeout")
        options=["silent",
        "timeout",
        "crossZoneCfg"];
    else if (zone=="Key")
        options=["silent",
        "newKeyZoneTriggerTypeCfg"];
    else if (zone=="Non-Alarm")
        options=["chime"];
    options.push('common');
    var liElements = document.querySelectorAll('#exampleModal1 li');
    for (var i = 0; i < liElements.length; i++) {
        var li = liElements[i];
        var containsOption=options.some(function(option){
            return li.classList.contains(option);
        });
        if (containsOption) {
            li.classList.remove("d-none");
        }
        else{
            li.classList.add("d-none");
        }
        /*if(li.classList.contains('common')){
            li.classList.remove("d-none");
        }*/
    }
    //pircam exception
    var detector=tab.parents("tr").find('td:nth-child(3)').text();
    var liElements = document.querySelectorAll('.common1');
    if(detector=="pircam"){
        for (var i = 0; i < liElements.length; i++) {
        liElements[i].classList.add("d-none");
        }
    }
    else{
        for (var i = 0; i < liElements.length; i++) {
        liElements[i].classList.remove("d-none");
        }
    }    
}

function updateParam(param){
    simpleTable.cell(rowIndex,1).data(param.name);
    simpleTable.cell(rowIndex,5).data(param.type);
    simpleTable.cell(rowIndex,12).data(param.sirendelay);
    simpleTable.cell(rowIndex,7).data(param.subsys);
    simpleTable.cell(rowIndex,30).data(param.armmode);
    simpleTable.cell(rowIndex,36).data(param.relatechan);
    param.relatepircam!=-1 ? simpleTable.cell(rowIndex,38).data([param.relatepircam]): simpleTable.cell(rowIndex,38).data([]);
    var type=param["type"];
    var obj=param[type];
    if(type=="Instant"){
        simpleTable.cell(rowIndex,16).data(obj.silent?1:0);
        simpleTable.cell(rowIndex,15).data(obj.chime?1:0);
        simpleTable.cell(rowIndex,17).data(obj.chimetype);
        simpleTable.cell(rowIndex,13).data(obj.stayaway?1:0);
        simpleTable.cell(rowIndex,26).data(obj.knock?1:0);
        simpleTable.cell(rowIndex,27).data(obj.knocktime);
        simpleTable.cell(rowIndex,18).data(obj.asso);
        simpleTable.cell(rowIndex,33).data(obj.assozone);
        simpleTable.cell(rowIndex,34).data(obj.assochan);
        simpleTable.cell(rowIndex,23).data(obj.assotime);
        simpleTable.cell(rowIndex,39).data(obj.armno?1:0);
    
    }
    else if(type=='Delay'){
        simpleTable.cell(rowIndex,16).data(obj.silent?1:0);
        simpleTable.cell(rowIndex,15).data(obj.chime?1:0);
        simpleTable.cell(rowIndex,17).data(obj.chimetype);
        simpleTable.cell(rowIndex,13).data(obj.stayaway?1:0);
        simpleTable.cell(rowIndex,9).data(obj.enter);
        simpleTable.cell(rowIndex,10).data(obj.exit);
        simpleTable.cell(rowIndex,11).data(obj.stay);
        simpleTable.cell(rowIndex,18).data(obj.asso);
        simpleTable.cell(rowIndex,33).data(obj.assozone);
        simpleTable.cell(rowIndex,34).data(obj.assochan);
        simpleTable.cell(rowIndex,23).data(obj.assotime);
        simpleTable.cell(rowIndex,31).data(obj.finaldoor?1:0);
        simpleTable.cell(rowIndex,32).data(obj.timerestart?1:0);
        simpleTable.cell(rowIndex,42).data(obj.reportenabled?1:0);
        simpleTable.cell(rowIndex,41).data(obj.report);
    }
    else if(type=='Follow'){
        simpleTable.cell(rowIndex,16).data(obj.silent?1:0);
        simpleTable.cell(rowIndex,15).data(obj.chime?1:0);
        simpleTable.cell(rowIndex,17).data(obj.chimetype);
        simpleTable.cell(rowIndex,13).data(obj.stayaway?1:0);
    }
    else if(type=='24h'){
        simpleTable.cell(rowIndex,16).data(obj.silent?1:0);
        simpleTable.cell(rowIndex,26).data(obj.knock?1:0);
        simpleTable.cell(rowIndex,27).data(obj.knocktime);
        simpleTable.cell(rowIndex,18).data(obj.asso);
        simpleTable.cell(rowIndex,33).data(obj.assozone);
        simpleTable.cell(rowIndex,34).data(obj.assochan);
        simpleTable.cell(rowIndex,23).data(obj.assotime);
    }
    else if(type=='Emergency' || type=="Fire" || type=='Gas' || type=='Medical' ){
        simpleTable.cell(rowIndex,16).data(obj.silent?1:0);
    }
    else if(type=='Timeout'){
        simpleTable.cell(rowIndex,16).data(obj.silent?1:0);
        simpleTable.cell(rowIndex,25).data(obj.timeout);
        simpleTable.cell(rowIndex,24).data(obj.timeouttype);
        simpleTable.cell(rowIndex,18).data(obj.asso);
        simpleTable.cell(rowIndex,33).data(obj.assozone);
        simpleTable.cell(rowIndex,34).data(obj.assochan);
        simpleTable.cell(rowIndex,23).data(obj.assotime);
    }
    else if(type=='key'){
        simpleTable.cell(rowIndex,16).data(obj.silent?1:0);
        simpleTable.cell(rowIndex,28).data(obj.newkey);
        simpleTable.cell(rowIndex,29).data(obj.zonestatus);
    }
    else if(type=='Non-Alarm'){
        simpleTable.cell(rowIndex,15).data(obj.chime?1:0);
        simpleTable.cell(rowIndex,17).data(obj.chimetype);
    }
    
}
const shock=document.getElementById('detps1');
const magnetic=document.getElementById('detps5');
const alarm= document.getElementById('detps8');
var initAlarmLog;
function updatelarmLogic(){
    if (shock.checked && magnetic.checked) {
    alarm.disabled = false;
   // alarm.removeAttribute('readonly');
    }
    else {
    alarm.value=initAlarmLog;
    alarm.disabled = true;
    //alarm.setAttribute('readonly', 'readonly');
    }
}
var serial="";
function getZones(){
    $('#master').prop('checked', false); 
$("#datatablesSimple2").DataTable().clear().draw();
$(this).attr("disabled", "disabled");
addZone.hide();
var device={serial:$("#serial1").val()};
//console.log($("#serial1").val());
$.ajax({
url: "/zones",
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
        title: 'Appareil introuvable!!',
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
    addZone.show();
    serial=$("#serial1").val();
    Swal.fire({
    title: 'Pas de zone',
    //text: 'Do you want to continue',
    icon: 'info',
    confirmButtonText: 'Ok'
    })
    }
    else {
        populateDataTable(response);
        addZone.show();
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
}
$("#search1").click(function(){
    getZones();
});
var simpleTable;
function populateDataTable(data) {
    
    $("#datatablesSimple2").DataTable().clear().draw();
    simpleTable=$('#datatablesSimple2').DataTable({
        "language": language,
       
        //paging: false,
        ordering: false,
        //info: true,
        scrollX: true,
        destroy: true,
        
        //searching: false,
        autoWidth: false,
        
    });
    simpleTable.columns([6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42]).visible(false);
    var row = 1;

    $.each(data, function (index, value) {
    $('#datatablesSimple2').dataTable().fnAddData( [
        
        /*0*/value.id,
        /*1*/value.name,
        /*2*/value.detetype,
        /*3*/value.serial,
        /*4*/value.subsys,
        /*5*/value.zonetype,
        '',
        /*7*/value.linkedsys, //0
        /*8*/value.suppsys, //1
        /*9*/value.enter, //2
        /*10*/value.exit, //3
        /*11*/value.stay, //4
        /*12*/value.siren, //5
        /*13*/value.stayaway, //6
        /*14*/value.relate, //7
        /*15*/value.chime, //8
        /*16*/value.silent, //9
        /*17*/value.warning, //10
        /*18*/value.asso, //11
        /*19*/value.suppzone, //12
        /*20*/value.alreadyzone, //13
        /*21*/value.suppipc, //14
        /*22*/value.alreadyipc, //15
        /*23*/value.assotime, //16
        /*24*/value.timeouttype, //17
        /*25*/value.timeout, //18
        /*26*/value.knock, //19
        /*27*/value.knocktime, //20
        /*28*/value.key, //21
        /*29*/value.zone, //22
        /*30*/value.armmode, //23
        /*31*/value.final, //24
        /*32*/value.restart, //25
        /*33*/value.assozone, //26
        /*34*/value.assochan, //27
        /*35*/value.maxchan, //28
        /*36*/value.relatedchan, //29
        /*37*/value.pircamsupp, //30
        /*38*/value.pircamzone, //31
        /*39*/value.armno, //32
        /*40*/value.relator, //33
       /*41*/ value.report,//34
       /*42*/ value.reportenabled,//35
        value.zoneAttrib,
        !["magnetic_Contact","panicButton","magnetShockDetector","passiveInfraredDetector","pircam"].includes(value.detetype)?"<a class='edit' title='Zone Edit' data-toggle='tooltip'><i class='fa-solid fa-pen-to-square'></i></a>":"<a class='edit' title='Modifier zone' data-toggle='tooltip'><i class='fa-solid fa-pen-to-square'></i></a><a class='edit1' title='Modifier Detecteur' data-toggle='tooltip'><i class='fa-solid fa-gear'></i></a>"
        
    ]);

    row++;
    });

}


// Add a click event listener to the document object
document.addEventListener('click', function(event) {
// Check if the target of the event is the input field or any of its descendants
const isInput = event.target === input || input.contains(event.target);

// If the target is the input field or any of its descendants, do nothing, otherwise, remove the is-invalid class
if (!isInput) {
input.classList.remove('is-invalid');
}
});

// Edit row on edit button click
var tab;
var rowIndex ;
var data;
$(document).on("click", ".edit", function(){

//buttonSave.removeAttribute('disabled');
tab=$(this);
rowIndex = $(this).closest('tr').index();
// Retrieve the data from columns 8 to 20
data = simpleTable.columns([7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42]).data();
document.getElementById('zonep1').value =$(this).parents("tr").find('td:nth-child(1)').text();
document.getElementById('zonep2').value =$(this).parents("tr").find('td:nth-child(2)').text();
var detector=$(this).parents("tr").find('td:nth-child(3)').text();
var select = $('#zonep3');
select.empty();
var options=[];
if(detector=="magnetic_Contact")
    options=["Instant","Delay","Follow","24h","Emergency","Timeout","Key","Non-Alarm"];
else if(detector=="panicButton"){
    options=["Emergency","Medical","Non-Alarm"];
}
else if(detector=="wirelessSmokeDetector"){
    options=["Fire", "Non-Alarm"]; 
}
else if(detector=="magnetShockDetector"){
    options=["Instant","Delay","Follow","24h","Emergency","Timeout","Key","Non-Alarm"];
}
else if(detector=="passiveInfraredDetector")
    options=["Instant","Delay","Follow","24h","Timeout","Non-Alarm"]
else if(detector=="pircam")
    options=["Instant","Delay","Follow","24h","Non-Alarm"];
else
    options=["Instant","Delay","Key","24h","Timeout","Non-Alarm"]
    
for (var i = 0; i < options.length; i++) {
    var option = $('<option></option>'); 
    option.text(options[i]);
    option.val(options[i]);
    select.append(option);
}
document.getElementById('zonep3').value =$(this).parents("tr").find('td:nth-child(6)').text();
var ul = $('#zonep4'); // Get the UL element
ul.empty(); // Remove any existing LI elements
var subsys=data[0][rowIndex];
var support=data[1][rowIndex];
for (var i = 0; i < support.length; i++) {
    var isChecked = subsys.includes(support[i]); // Check if the current support value is in the subsys array
  
    var li = $('<li>').addClass('common') // Create a new LI element
    var label = $('<label>'); // Create a new label element
    var input = $('<input>').attr({
      type: 'checkbox',
      name: 'zonep4[]',
      id:support[i],
      value:support[i],
      class: 'form-check-input',
      checked: isChecked // Set the checked property based on whether or not the support value is in the subsys array
    });// Create a new checkbox input element
  
    label.append(input); // Append the checkbox input element to the label
    label.append(' Partition ' + support[i]); // Append the support value to the label
    li.append(label); // Append the label to the LI element
    ul.append(li); // Append the LI element to the UL list
}
document.getElementById('zonep18').value =data[23][rowIndex];
document.getElementById('zonep5').value =data[2][rowIndex];
document.getElementById('zonep6').value =data[3][rowIndex];
document.getElementById('zonep7').value =data[4][rowIndex];
data[25][rowIndex] ? $("#zonep27").prop("checked", true):$("#zonep27").prop("checked", false);
data[35][rowIndex] ? $("#zonep28").prop("checked", true):$("#zonep28").prop("checked", false);
document.getElementById('zonep29').value =data[34][rowIndex];
select = $('#zonep8');
select.empty();
options=[0,
    5,
    10,
    20,
    30,
    40,
    50,
    60,
    70,
    80,
    90,
    100,
    110,
    120];
for (var i = 0; i < options.length; i++) {
    var option = $('<option></option>'); 
    option.text(options[i]);
    option.val(options[i]);
    select.append(option);
}
document.getElementById('zonep8').value =data[5][rowIndex];
data[6][rowIndex] ? $("#zonep9").prop("checked", true):$("#zonep9").prop("checked", false);
//data[7][rowIndex] ? $("#zonep10").prop("checked", true):$("#zonep10").prop("checked", false);
data[8][rowIndex] ? $("#zonep11").prop("checked", true):$("#zonep11").prop("checked", false);
document.getElementById('zonep12').value =data[10][rowIndex];
data[9][rowIndex] ? $("#zonep13").prop("checked", true):$("#zonep13").prop("checked", false);
/*** */
select = $('#zonep14');
select.empty();
var asso=data[11][rowIndex];
var suppzone=data[12][rowIndex];
var assozone=data[26][rowIndex];
var suppipc=data[14][rowIndex];
var assochan=data[27][rowIndex];
for (var i = 0; i < suppzone.length; i++) {
  var option = $('<option></option>'); 
  option.text('Zone '+suppzone[i]);
  option.val('zone'+suppzone[i]);
  select.append(option);
}
for (var i = 0; i < suppipc.length; i++) {
  var option = $('<option></option>');
  option.text('IPC '+suppipc[i]); 
  option.val('ipc'+suppipc[i]);
  select.append(option); 
}
var option = $('<option></option>'); // Create a new <option> element
option.text('None'); // Set the text for the option
option.val('none'); // Set the value for the option (if needed)
select.append(option); // Append the option to the select element
if(asso==0) select.val('none');
else{
    if(assozone.length==1){
        var option = $('<option></option>');
        option.text('Zone '+assozone[0]); 
        option.val('zone'+assozone[0]);
        option.attr('selected', true);
        select.append(option); 
    }
    else if(assochan.length==1){
        var option = $('<option></option>');
        option.text('IPC '+assochan[0]); 
        option.val('ipc'+assochan[0]);
        option.attr('selected', true);
        select.append(option); 
    }
}
/**** */
select = $('#zonep15');
select.empty();
var maxchan=data[28][rowIndex];
var relatedchan=data[29][rowIndex]
for (var i = 0; i <maxchan.length; i++) {
    var option = $('<option></option>');
    option.text('IPC '+maxchan[i]); 
    option.val(maxchan[i]);
    select.append(option); 
}
var option = $('<option></option>');
option.text('None'); 
option.val('0');
select.append(option);
select.val(relatedchan);
/**** */
select=$('#zonep16');
select.empty();
var supppir=data[30][rowIndex];
var pir=data[31][rowIndex];
for(var i=0;i<supppir.length;i++){
    var option = $('<option></option>');
    option.text('Zone '+supppir[i]); 
    option.val(supppir[i]);
    select.append(option); 
}
var option = $('<option></option>');
option.text('None'); 
option.val(-1);
select.append(option); 
select.val(-1);
if(pir.length==0) select.val(-1);
else{
    var select1 = document.getElementById('zonep16');
    var optionExists = Array.from(select1.options).some(function(option) {
    return option.value == pir[0];
    });
    if(!optionExists){
        var option = $('<option></option>');
        option.text('Zone '+pir[0]); 
        option.val(pir[0]);
        select.append(option);  
    }
    select.val(pir[0]);
}
if(supppir.length==0) select
/*** */
document.getElementById('zonep17').value =data[16][rowIndex];
data[19][rowIndex] ? $("#zonep19").prop("checked", true):$("#zonep19").prop("checked", false);
document.getElementById('zonep20').value =data[20][rowIndex];
document.getElementById('zonep21').value =data[18][rowIndex];
document.getElementById('zonep22').value =data[17][rowIndex];
data[24][rowIndex] ? $("#zonep23").prop("checked", true):$("#zonep23").prop("checked", false);
document.getElementById('zonep24').value =data[21][rowIndex];
document.getElementById('zonep25').value =data[22][rowIndex];
data[32][rowIndex] ? $("#zonep26").prop("checked", true):$("#zonep26").prop("checked", false);
zoneType();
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
    var checkedIds = [];
    var checkboxes = $('#zonep4 input[type=checkbox]');
    checkboxes.each(function() {
    if (this.checked) {
        checkedIds.push(parseInt(this.id));
    }
    });
    var param={
    serial:serial,
    id:document.getElementById('zonep1').value,
    name:document.getElementById('zonep2').value,
    type:document.getElementById('zonep3').value,
    sirendelay:document.getElementById('zonep8').value,
    seq:tab.parents("tr").find('td:nth-child(4)').text(),
    relate:data[7][rowIndex],
    detectortype:tab.parents("tr").find('td:nth-child(3)').text(),
    subsys:checkedIds,
    armmode:document.getElementById('zonep18').value,
    relatechan:parseInt(document.getElementById('zonep15').value),
    relator:data[33][rowIndex],
    relatepircam:parseInt(document.getElementById('zonep16').value),
    
    }
    var type=param["type"];
    var obj={};
    if(type=="Instant"){
        obj["silent"]=document.getElementById('zonep13').checked;
        obj["chime"]=document.getElementById('zonep11').checked;
        obj["chimetype"]=document.getElementById('zonep12').value;
        obj["stayaway"]=document.getElementById('zonep9').checked;
        obj["knock"]=document.getElementById('zonep19').checked;
        obj["knocktime"]=document.getElementById('zonep20').value;
        var cross=document.getElementById('zonep14').value
        obj["asso"]=cross=='none'? 0:1;
        obj["assotime"]=document.getElementById('zonep17').value;
        obj["assozone"]=cross=='none' || !cross.includes("zone")? []:[parseInt(cross.substring((4)))];
        obj["assochan"]=cross=='none' || !cross.includes("ipc")? []:[parseInt(cross.substring((3)))];
        obj["armno"]=document.getElementById('zonep26').checked;
    }
    else if(type=='Delay'){
        obj["silent"]=document.getElementById('zonep13').checked;
        obj["chime"]=document.getElementById('zonep11').checked;
        obj["chimetype"]=document.getElementById('zonep12').value;
        obj["stayaway"]=document.getElementById('zonep9').checked;
        obj["enter"]=document.getElementById('zonep5').value;
        obj["exit"]=document.getElementById('zonep6').value;
        obj["stay"]=document.getElementById('zonep7').value;
        var cross=document.getElementById('zonep14').value
        obj["asso"]=cross=='none'? 0:1;
        obj["assotime"]=document.getElementById('zonep17').value;
        obj["assozone"]=cross=='none' || !cross.includes("zone")? []:[parseInt(cross.substring((4)))];
        obj["assochan"]=cross=='none' || !cross.includes("ipc")? []:[parseInt(cross.substring((3)))];
        obj["finaldoor"]=document.getElementById('zonep23').checked;
        obj["timerestart"]=document.getElementById('zonep27').checked;
        obj["report"]=document.getElementById('zonep29').value;
        obj["reportenabled"]=document.getElementById('zonep28').checked;
    }
    else if(type=='Follow'){
        obj["silent"]=document.getElementById('zonep13').checked;
        obj["chime"]=document.getElementById('zonep11').checked;
        obj["chimetype"]=document.getElementById('zonep12').value;
        obj["stayaway"]=document.getElementById('zonep9').checked;
    }
    else if(type=='24h'){
        obj["silent"]=document.getElementById('zonep13').checked;
        obj["knock"]=document.getElementById('zonep19').checked;
        obj["knocktime"]=document.getElementById('zonep20').value;
        var cross=document.getElementById('zonep14').value
        obj["asso"]=cross=='none'? 0:1;
        obj["assotime"]=document.getElementById('zonep17').value;
        obj["assozone"]=cross=='none' || !cross.includes("zone")? []:[parseInt(cross.substring((4)))];
        obj["assochan"]=cross=='none' || !cross.includes("ipc")? []:[parseInt(cross.substring((3)))];
    }
    else if(type=='Emergency' || type=="Fire" || type=='Gas' || type=='Medical' ){
        obj["silent"]=document.getElementById('zonep13').checked;
    }
    else if(type=='Timeout'){
        obj["silent"]=document.getElementById('zonep13').checked;
        obj["timeout"]=document.getElementById('zonep21').value;
        obj["timeouttype"]=document.getElementById('zonep22').value;
        var cross=document.getElementById('zonep14').value
        obj["asso"]=cross=='none'? 0:1;
        obj["assotime"]=document.getElementById('zonep17').value;
        obj["assozone"]=cross=='none' || !cross.includes("zone")? []:[parseInt(cross.substring((4)))];
        obj["assochan"]=cross=='none' || !cross.includes("ipc")? []:[parseInt(cross.substring((3)))];
    }
    else if(type=='key'){
        obj["silent"]=document.getElementById('zonep13').checked;
        obj["newkey"]=document.getElementById('zonep24').value;
        obj["zonestatus"]=document.getElementById('zonep25').value;
    }
    else if(type=='Non-Alarm'){
        obj["chime"]=document.getElementById('zonep11').checked;
        obj["chimetype"]=document.getElementById('zonep12').value;
    }
    param[type]=obj;
   // console.log(param);
    $.ajax({
    url: "/update-zone",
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
    updateParam(param);}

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

var selectZoneType = document.getElementById('zonep3');
selectZoneType.addEventListener('change', function(event) {
zoneType();

});
///detector param
var inputList=[];
function closeModal1() {
    document.getElementById("backdrop2").style.display = "none"
    document.getElementById("exampleModal2").style.display = "none"
    document.getElementById("exampleModal2").classList.remove("show");
}
function openModal1(param,data){
    document.getElementById('detp1').value=param["id"];
    document.getElementById('detp2').value=param["detector"];
    data.led?$("#detp3").prop("checked",true):$("#detp3").prop("checked",false);
    document.getElementById('detp4').value=data.heart;
    document.getElementById('detps6').value=data.ex;
    var options=["common2"];
    var liElements = document.querySelectorAll('#exampleModal2 li');
    if(param.detector=="magnetic_Contact"){
        options.push("magnetic");
        data.magnetic?$("#detps5").prop("checked",true):$("#detps5").prop("checked",false);
        if(data["input"].length>0){
            inputList=data.input;
            document.getElementById('detps9').value=data["input"][0]["id"];
            data["input"][0]["enabled"]?$("#detps10").prop("checked",true):$("#detps10").prop("checked",false);
            document.getElementById('detps11').value=data["input"][0]["mode"];
            document.getElementById('detps12').value=data["input"][0]["pulse"];
            document.getElementById('detps13').value=data["input"][0]["time"];
            document.getElementById('detps14').value=data["input"][0]["zone"];
        }
    }
    else if(param.detector=="passiveInfraredDetector"){
        options.push("passive");
        document.getElementById('detpp6').value=data.trilimit;
        document.getElementById('detpp5').value=data.sens;
    }
    else if(param.detector=="pircam"){
        options.push("pircam");
        document.getElementById('detpp1').value=data.trinum;
        document.getElementById('detpp2').value=data.tritime;
        document.getElementById('detpp3').value=data.picreso;
        document.getElementById('detpp4').value=data.picnum;
        document.getElementById('detpp5').value=data.sens;
    }
    else if(param.detector=="panicButton"){
        options.push("panic");
        data.polling?$("#detpp11").prop("checked",true):$("#detpp11").prop("checked",false);
        document.getElementById('detpp7').value=data.panic;
        document.getElementById('detpp8').value=data.work;
        document.getElementById('detpp9').value=data.trigger;
        //relay
        var select=$('#detpp10');
        select.empty();
        var option = $('<option></option>'); // Create a new <option> element
        option.text('None'); // Set the text for the option
        option.val('-1'); // Set the value for the option (if needed)
        select.append(option);
        for (var i = 0; i < data.supp.length; i++) {
            var option = $('<option></option>'); 
            option.text('Relay '+data.supp[i]);
            option.val(data.supp[i]);
            select.append(option);
        }
        if(data.asso.length==0) select.val('-1');
        else{
            var select1 = document.getElementById('detpp10');
            var optionExists = Array.from(select1.options).some(function(option) {
            return option.value == data.asso[0];
            });
            if(!optionExists){
            var option = $('<option></option>');
            option.text('Relay '+data.asso[0]); 
            option.val(data.asso[0]);
            select.append(option);; 
            }
            select.val(data.asso[0]);
        }
        
    }
    else if(param.detector=="magnetShockDetector"){
        options.push("shock");
        data.shock?$("#detps1").prop("checked",true):$("#detps1").prop("checked",false);
        document.getElementById('detps2').value=data.sens;
        data.tiltdet?$("#detps3").prop("checked",true):$("#detps3").prop("checked",false);
        document.getElementById('detps4').value=data.tiltang;
        data.magnetic?$("#detps5").prop("checked",true):$("#detps5").prop("checked",false);
        document.getElementById('detps7').value=data.same;
        document.getElementById('detps8').value=data.alarm;
        if(data["input"].length>0){
            inputList=data.input;
            document.getElementById('detps9').value=data["input"][0]["id"];
            data["input"][0]["enabled"]?$("#detps10").prop("checked",true):$("#detps10").prop("checked",false);
            document.getElementById('detps11').value=data["input"][0]["mode"];
            document.getElementById('detps12').value=data["input"][0]["pulse"];
            document.getElementById('detps13').value=data["input"][0]["time"];
            document.getElementById('detps14').value=data["input"][0]["zone"];
            
        }
    }
    for (var i = 0; i < liElements.length; i++) {
        var li = liElements[i];
        var containsOption=options.some(function(option){
            return li.classList.contains(option);
        });
        if (containsOption) {
            li.classList.remove("d-none");
        }
        else{
            li.classList.add("d-none");
        }
      
    }
    if(param.detector=="magnetShockDetector" || param.detector=="magnetic_Contact"){
        if(data["input"][0]["zone"]==-1){
            document.getElementById("inputzone").classList.add("d-none");
        }
        else{
            document.getElementById("inputzone").classList.remove("d-none");
        }
    }
    if(param.detector=="panicButton"){
        if(data.work=="autoControl"){
            document.getElementById("autoControl").classList.remove("d-none");
        }
        else{
            document.getElementById("autoControl").classList.add("d-none");
        }
    }
    initAlarmLog=alarm.value;

    updatelarmLogic();
    
    document.getElementById("backdrop2").style.display = "block"
    document.getElementById("exampleModal2").style.display = "block"
    document.getElementById("exampleModal2").classList.add("show");
    const closeButton = document.querySelector('#exampleModal2 .btn-close');
    const modal = new bootstrap.Modal(document.querySelector('#exampleModal2'));

    closeButton.addEventListener('click', function() {
    closeModal1();
    });

}
$(document).on("click", ".edit1", function(){
tab=$(this);
rowIndex = $(this).closest('tr').index();
var param={
    serial:serial,
    id:$(this).parents("tr").find('td:nth-child(1)').text(),
    detector:$(this).parents("tr").find('td:nth-child(3)').text()
}
$.ajax({
    url: "/detector",
    type: "POST",
    dataType: "json",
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
    
        var data=response;
        console.log(data);
        //console.log(datatablesSimple);
        if(response.status==0){
            Swal.fire({
            title: 'Appareil introuvable!!',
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
            openModal1(param,data);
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

});
$("#saveBtn2").click(function(){
    var param={
        serial:serial,
        id:tab.parents("tr").find('td:nth-child(1)').text(),
        detector:tab.parents("tr").find('td:nth-child(3)').text(),
        led:document.getElementById('detp3').checked,
        heart:document.getElementById('detp4').value,
        ex:document.getElementById('detps6').value

    }
    if(param.detector=="magnetic_Contact"){
        param["magnetic"]=document.getElementById('detps5').checked;
        param["input"]=[];
        param["input"].push({});
        param["input"][0]["id"]=document.getElementById('detps9').value;
        param["input"][0]["enabled"]=document.getElementById('detps10').checked;
        param["input"][0]["mode"]=document.getElementById('detps11').value;
        param["input"][0]["pulse"]=document.getElementById('detps12').value;
        param["input"][0]["time"]=document.getElementById('detps13').value;
    }
    else if(param.detector=="pircam"){
        param["trinum"]=document.getElementById('detpp1').value;
        param["tritime"]=document.getElementById('detpp2').value;
        param["picreso"]=document.getElementById('detpp3').value;
        param["picnum"]=document.getElementById('detpp4').value;
        param["sens"]=document.getElementById('detpp5').value;

    }
    else if(param.detector=="panicButton"){

        param["work"]=document.getElementById('detpp8').value;
        param["trigger"]=document.getElementById('detpp9').value;
        param["polling"]=document.getElementById('detpp11').checked;
        //relay
        param["asso"]=document.getElementById('detpp10').value;
        if(param.work=="autoControl" && param.asso==-1){
            $("#detpp10").addClass("is-invalid");
            

            return;
        }
        $("#detpp10").removeClass("is-invalid");
    }
    else if(param.detector=="magnetShockDetector"){
        param["shock"]=document.getElementById('detps1').checked;
        param["sens"]=document.getElementById('detps2').value;
        param["tiltdet"]=document.getElementById('detps3').checked;
        param["tiltang"]=document.getElementById('detps4').value;
        param["magnetic"]=document.getElementById('detps5').checked;
        param["same"]=document.getElementById('detps7').value;
        param["alarm"]=document.getElementById('detps8').value;
        param["input"]=[];
        param["input"].push({});
        param["input"][0]["id"]=document.getElementById('detps9').value;
        param["input"][0]["enabled"]=document.getElementById('detps10').checked;
        param["input"][0]["mode"]=document.getElementById('detps11').value;
        param["input"][0]["pulse"]=document.getElementById('detps12').value;
        param["input"][0]["time"]=document.getElementById('detps13').value;

    }
    else if(param.detector=="passiveInfraredDetector"){
        param["trilimit"]=document.getElementById('detpp6').value;
        param["sens"]= document.getElementById('detpp5').value;
    }
    $.ajax({
        url: "/update-detector",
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
        success: function (response) {Swal.close();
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
                updateParam(param);}
    
            } catch (e) {
                // Handle the case where the response body contains invalid JSON data
                console.error("Error parsing JSON response:", e);
            }
        },
        error: function (xhr, status, error) {Swal.close();
            // Handle error response from server
            if (xhr.status === 400) {
                Swal.fire({
                    title: 'Bad Request!',
                    // text: 'Do you want to continue',
                    icon: 'error',
                    confirmButtonText: 'Ok'
                });
            } else if (xhr.status === 500) {
                Swal.fire({
                    title: xhr.responseText,
                    // text: 'Do you want to continue',
                    icon: 'error',
                    confirmButtonText: 'Ok'
                });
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
document.getElementById('detps9').addEventListener('change', function(event) {
    var i=document.getElementById('detps9').value;
    inputList[i-1]["enabled"]?$("#detps10").prop("checked",true):$("#detps10").prop("checked",false);
    document.getElementById('detps11').value=inputList[i-1]["mode"];
    document.getElementById('detps12').value=inputList[i-1]["pulse"];
    document.getElementById('detps13').value=inputList[i-1]["time"];
    document.getElementById('detps14').value=inputList[i-1]["zone"];
    if(inputList[i-1]["zone"]==-1){
        document.getElementById("inputzone").classList.add("d-none");
    }
    else{
        document.getElementById("inputzone").classList.remove("d-none");
    }

});
document.getElementById('detpp8').addEventListener('change', function(event) {
    if(document.getElementById('detpp8').value=="autoControl"){
        document.getElementById("autoControl").classList.remove("d-none");
    }
    else{
        document.getElementById("autoControl").classList.add("d-none");
    }

});
document.getElementById('detpp10').addEventListener('change', function(event) {
    if(document.getElementById('detpp10').value!=-1){
        $("#detpp10").removeClass("is-invalid");
    }
    else{
        $("#detpp10").addClass("is-invalid");
    }

});
magnetic.addEventListener('change',updatelarmLogic);
shock.addEventListener('change',updatelarmLogic);
const heartArray = [
    60, 120, 180, 240, 300, 360, 420, 480, 540, 600, 660, 720,
    780, 840, 900, 960, 1020, 1080, 1140, 1200, 1260, 1320,
    1380, 1440, 1500, 1560, 1620, 1680, 1740, 1800
];
heartArray.forEach((seconds) => {
    const option = document.createElement('option');
    option.value = seconds;
    option.textContent =  Math.floor(seconds / 60) + ' minutes';
    document.getElementById('detp4').appendChild(option);
});
const pulseArray = [2,4,6,8,10,12,14,16,18,20,22,24,26,28,30];
pulseArray.forEach((pulse) => {
    const option = document.createElement('option');
    option.value = pulse;
    option.textContent =  pulse;
    document.getElementById('detps12').appendChild(option);
});
const timeoutArray = [10,20,30,40,50,60];
timeoutArray.forEach((seconds) => {
    const option = document.createElement('option');
    option.value = seconds;
    option.textContent =  seconds+ ' seconds';
    document.getElementById('detps13').appendChild(option);
});
const tritimeArray = [ 10,30,45,60,120];
tritimeArray.forEach((seconds) => {
    const option = document.createElement('option');
    option.value = seconds;
    option.textContent =  seconds+ ' seconds';
    document.getElementById('detpp2').appendChild(option);
});
/****NEW ZONE *********** */

$(".add-zone").click(function(){
    openModalZone();
});
function openModalZone() {
    inputZone.value="";
    inputZone.classList.remove('is-invalid');

    var select=$('#zoneType');
    select.empty();
    const selectElement = document.getElementById("zoneType");
  
    for (const key in detectorModels) {
        if (detectorModels.hasOwnProperty(key)) {
            if(m.includes(key)){
            const option = document.createElement("option");
            option.value = key;
            option.textContent =detectorModels[key];
            selectElement.appendChild(option);
            }
        }
    }
    document.getElementById("backdropZone").style.display = "block"
    document.getElementById("exampleModalZone").style.display = "block"
    document.getElementById("exampleModalZone").classList.add("show");
    const closeButton = document.querySelector('#exampleModalZone .btn-close');
    const modal = new bootstrap.Modal(document.querySelector('#exampleModalZone'));

    closeButton.addEventListener('click', function() {
    closeModalZone();
    });
}
function closeModalZone() {
    document.getElementById("backdropZone").style.display = "none"
    document.getElementById("exampleModalZone").style.display = "none"
    document.getElementById("exampleModalZone").classList.remove("show");
}
$("#saveBtnZone").click(function(){
    let timerInterval
    Swal.fire({
      title: 'Ajout d’une Zone...',
      timerProgressBar: true,
      allowOutsideClick: false,
      allowEscapeKey: false,
       didOpen: () => {
        Swal.showLoading()

      }
    })
    var param={
    serial:serial,
    zoneSerial:document.getElementById('zoneSerial').value,
    model:document.getElementById('zoneType').value,

    }

    $.ajax({
    url: "/add-zone",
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
    },
    complete: function () {
        closeModalZone();
    }
    });

    

});
$("#cancelBtnZone").click(function(){

    closeModalZone();
});