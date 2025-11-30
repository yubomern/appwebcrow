$("#datepicker").datetimepicker({
    defaultDate: new Date(), // Today's date
    defaultTime: "00:00",
});
$("#datepicker1").datetimepicker({
    defaultDate: new Date(),  // Today's date
    defaultTime: "23:56",
});
//logs mionr val <=============> text
var txtMinor=[];
var valMinor=[];
// Reference the input element and the button you want to enable/disable
const inputSerial = document.getElementById('serialLog');
const searchLog = document.getElementById('searchLog'); // Assuming 'searchLog' is the ID of the button you want to enable/disable
searchLog.setAttribute('disabled', '');
// Check if the value matches the specified pattern
inputSerial.addEventListener('input', function (event) {
const isValid = event.target.validity.valid;

// Toggle the invalid feedback and button disabled state
if (isValid) {
    inputSerial.classList.remove('is-invalid');
    searchLog.removeAttribute('disabled');
} else {
    inputSerial.classList.add('is-invalid');
    searchLog.setAttribute('disabled', '');
}
});
// Event listener for handling date changes
/*$("#datepicker, #datepicker1").on("change", function () {
    var selectedDate = $("#datepicker").val();
    var localDate = new Date(selectedDate); // Date in local timezone
    var utcDate = new Date(localDate.getTime() - (localDate.getTimezoneOffset() * 60000)); // Convert to UTC
    var isoDate = utcDate.toISOString(); // Get ISO 8601 format in UTC
    console.log("Selected ISO 8601 date:", isoDate);
 
});
$("#datepicker1").on("change", function () {
    var selectedDate = $("#datepicker1").val();
    var localDate = new Date(selectedDate); // Date in local timezone
    var utcDate = new Date(localDate.getTime() - (localDate.getTimezoneOffset() * 60000)); // Convert to UTC
    var isoDate = utcDate.toISOString(); // Get ISO 8601 format in UTC
    console.log("Selected ISO 8601 date:", isoDate);
  
});*/
function dateFormat(val){
    var localDate = new Date(val); // Date in local timezone
    var utcDate = new Date(localDate.getTime() - (localDate.getTimezoneOffset() * 60000)); // Convert to UTC
    var isoDate = utcDate.toISOString(); // Get ISO 8601 format in UTC
    console.log("Selected ISO 8601 date:", isoDate);
    return isoDate;
}
function dateFormat1(val){
    const inputDate = new Date(val);

    /*const year = inputDate.getFullYear();
    const month = String(inputDate.getMonth() + 1).padStart(2, '0');
    const day = String(inputDate.getDate()).padStart(2, '0');
    const hours = String(inputDate.getHours()).padStart(2, '0');
    const minutes = String(inputDate.getMinutes()).padStart(2, '0');
    const seconds = String(inputDate.getSeconds()).padStart(2, '0');

    const outputDateString = `${year}/${month}/${day} ${hours}:${minutes}:${seconds}`;
    */
    return inputDate.toISOString().slice(0, 19).replace('T', ' ');
}
$("#logs").on("submit", function (event) {
    event.preventDefault();
    // Check if the start date is before the end date
    var startDateInput = $("#datepicker");
    var endDateInput = $("#datepicker1");
    if ( !startDateInput.val()) {
    startDateInput.addClass("is-invalid");
    return;
    } else {
    startDateInput.removeClass("is-invalid");

    }
    if ( !endDateInput.val()) {
    endDateInput.addClass("is-invalid");
    return;
    } else {
    endDateInput.removeClass("is-invalid");
    }
    var startDate = new Date(startDateInput.val().split('-'));
    var endDate = new Date(endDateInput.val());
    if ( endDate < startDate) {
      startDateInput.addClass("is-invalid");
      endDateInput.addClass("is-invalid");
      return;
    } else {
      startDateInput.removeClass("is-invalid");
      endDateInput.removeClass("is-invalid");
    }
    $("#datatablesSimple3").DataTable().clear().draw();
    param={
        searchID:uuidv4(),
        serial:document.getElementById('serialLog').value,
        major:document.getElementById('logp1').value,
        minor:document.getElementById('logp2').value,
        start:dateFormat($("#datepicker").val()),
        end:dateFormat($("#datepicker1").val())
    }
    $.ajax({
        url: "/logs-search",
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
        var data = JSON.parse(JSON.stringify(response));
        if(data.status==0){
            Swal.fire({
            title: 'Appareil introuvable!',
            //text: 'Do you want to continue',
            icon: 'error',
            confirmButtonText: 'Ok'
            })
           
        }
        else if(data.status==1){
            Swal.fire({
            title: 'Appareil hors ligne!',
    text: "L'appareil n'est pas connecté au serveur d'application principal",
            //text: 'Do you want to continue',
            icon: 'error',
            confirmButtonText: 'Ok'
            })
      
        }
        else if(data.count>0){
        Swal.fire({
        //title: 'Good Job!',
        //text: 'Do you want to continue',
        icon: 'success',
        confirmButtonText: 'Ok'
        })
        populateLogs(data);
        }
        else{
            Swal.fire({
                //title: 'Good Job!',
                text: 'Echec de la recherche.',
                icon: 'warning',
                confirmButtonText: 'Ok'
            });
            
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
        }
        });

});
function populateLogs(param){
   // $("#datatablesSimple3").DataTable().clear().draw();
    simpleTable=$('#datatablesSimple3').DataTable({
        "language": language,
        scrollX: true,
        destroy: true,
        order: [],
        autoWidth: false,
        //columnDefs: [ { orderable: false, targets: [1,2,3,4,5,6,7,8]}],
       // responsive: true,
        columnDefs: [ {
            targets: 0,
            render: function ( data, type, row ) {
                const dataAsString = String(data); // Convert data to a string
                return dataAsString.length > 20 ?
                '<span title="'+dataAsString+'">'+dataAsString.substr(0, 20)+'...</span>' :
                dataAsString;
            },
            

        },
        {
            targets: 2,
            render: function ( data, type, row ) {
                const dataAsString = String(data); // Convert data to a string
                return dataAsString.length > 20?
                '<span title="'+dataAsString+'">'+dataAsString.substr(0, 20)+'...</span>' :
                dataAsString;
            },
            

        },
        {
            targets: 3,
            render: function ( data, type, row ) {
                const dataAsString = String(data); // Convert data to a string
                return dataAsString.length > 20 ?
                '<span title="'+dataAsString+'">'+dataAsString.substr(0, 20)+'...</span>' :
                dataAsString;
            },
            

        }
         
    
    ]
    
    });
    var str,major,minor,i;
    $.each(param.items, function (index, value) {
    str = value.meta.split("/");
    if(str[1]=="Alarm") major="Alarme";
    else if(str[1]=="Operation") major="Opération";
    else if(str[1]=="Exception") major="Erreur";
    else if(str[1]=="Event") major="Événement";
    else if(str[1]=="Mandatory") major="Obligatoire";
    var res=helper(str[1]);
    var minorArry=res[0];
    var text=res[1];
    
    i=minorArry.indexOf(str[2]);
    if(i==-1) minor="";
    else minor=text[i];
    //var date=new Date(value.date);
    $('#datatablesSimple3').dataTable().fnAddData( [
        
        /*0*/dateFormat1(value.date),
        major,
        minor,
        value.name,
        value.ip,
        value.object,
        value.param

        
    ]);
    });

}
function uuidv4() {
    return 'xxxxxxxx-xxxx-4xxx-yxxx-xxxxxxxxxxxx'
    .replace(/[xy]/g, function (c) {
        const r = Math.random() * 16 | 0, 
            v = c == 'x' ? r : (r & 0x3 | 0x8);
        return v.toString(16);
    });
}
function logsType(val,txt){
    var major=document.getElementById('logp1').value;
    var res=helper(major);
    var minor=res[0];
    var text=res[1];
   // console.log(major);
    var select = $('#logp2');
    select.empty();
    for (var i = 0; i < minor.length; i++) {
        var option = $('<option></option>'); 
        option.text(text[i]);
        option.val(minor[i]);
        select.append(option);
    }
    val=minor;
    txt=text;
}
function helper(major){
    var minor=[];
    var text=[];
    if(major=="all"){
        minor.push("all");
        text.push("Tous types");
    }
    else if(major=="Alarm"){
        minor=["all","shortCircuit", "brokenCircuit", "alarmReset", "alarmNormal", "passwordError", "idCardIllegally", "keyPADRemove", "keyPADRemoveRestore", "UrgencyBtnON", "UrgencyBtnOFF", "virtualDefenceBandit", "virtualDefenceFire", "virtualDefenceUrgent", "motDetStart", "motDetStop", "hideAlarmStart", "hideAlarmStop", "UPSAlarm", "UPSAlarmRestore", "electricityMeterAlarm", "electricityMeterAlarmRestore", "switchPowerAlarm", "switchPowerAlarmRestore", "transformerTempAlarm", "transformerTempAlarmRestore", "tempHumiAlarm", "tempHumiAlarmRestore", "GasDetectSys", "GasDetectSysRestore", "waterLevelSensorAlarm", "waterLevelSensorAlarmRestore", "dustNoiseAlarm", "dustNoiseAlarmRestore", "environmentalLogger", "environmentalLoggerAlarm", "triggerTemper", "triggerTemperRestore", "consult", "consultRestore", "wirelessOutputModTamperEvident", "wirelessOutputModTamperEvidentReset", "wirelessRepeaterTamperEvident", "wirelessRepeaterTamperEvidentReset", "wirelessSirenTamperEvident", "wirelessSirenTamperEvidentReset", "wirelessKeypadTamperEvident", "wirelessKeypadTamperEvidentReset", "wirelessCardReaderTamperEvident", "wirelessCardReaderTamperEvidentReset", "medicalAlarm", "medicalAlarmRestored", "instantAlarm", "instantAlarmRestored", "fireAlarm", "fireAlarmRestored", "silentPanicAlarm", "audiblePanicAlarm", "audiblePanicAlarmRestored", "timeoutAlarm", "timeoutAlarmRestored", "panicAlarm", "burglaryAlarm", "burglaryAlarmRestored", "perimeterAlarm", "perimeterAlarmRestored", "delayAlarm", "delayAlarmRestored", "gasLeakageAlarm", "gasLeakageAlarmRestored", "interiorBurglaryAlarm", "interiorBurglaryRestored", "24HAlarm", "24HAlarmRestored", "virtualDefenceMedicineAlarm", "mcInput1Alarm", "mcInput2Alarm", "mcInput1Tamper", "mcInput2Tamper", "mcInput1AlarmRestored", "mcInput2AlarmRestored", "mcInput1TamperRestored", "mcInput2TamperRestored", "devRemove", "devRemoveRestore", "24HZoneAlarm", "24HZoneRestored", "relayModTamperInputAlarm", "relayModTamperInputRestored", "TransmitterTamperEvident", "TransmitterTamperEvidentReset", "displacementAlarm", "displacementAlarmRestored", "ShelterAlarm", "ShelterAlarmRestored", "ConfirmedAlarm", "ConfirmedAlarmRestored", "fieldDetectionStart", "fieldDetectionStop", "lineCrossingAlarm", "lineCrossingAlarmRestored", "regionEntranceStart", "regionExitingStart", "fireSourceAlarm", "fireSourceAlarmRestored", "highTemperaturePreAlarm", "highTemperaturePreAlarmRestored", "highTemperatureAlarm", "highTemperatureAlarmRestored", "lowTemperaturePreAlarm", "lowTemperaturePreAlarmRestored", "lowTemperatureAlarm", "lowTemperatureAlarmRestored", "RS-485AlarmInputModuleEvident", "RS-485AlarmInputModuleTamperReset", "wiredSirenTamperEvident", "wiredSirenTamperEvidentReset", "wiredOutputModuleTamperEvident", "wiredOutputModuleTamperEvidentReset", "ZoneFaultAlarm", "ZoneFaultAlarmRestore", "panicAlarmRestored", "silentPanicAlarmRestored"];
        text=["Tous types",
            "Appareil de zone activé",
            "Alarme dans la zone",
            "Réinitialisation de l'alarme",
            "Retour à la normale",
            "Mot de passe incorrect (3 fois de suite)",
            "Identifiant de tag non valide",
            "Capot du clavier ouvert",
            "Capot du clavier rétabli",
            "Bouton de panique activé",
            "Bouton de panique rétabli",
            "Alarme instrusion zone virtuelle",
            "Alarme incendie de zone virtuelle",
            "Alarme panique de zone virtuelle",
            "Alarme détection de mouvement déclenchée",
            "Alarme détection de mouvement arrêtée",
            "Début de la détection de sabotage",
            "Fin de la détection de sabotage",
            "Alarme de l'onduleur",
            "Fin d'alarme de l'onduleur",
            "Alarme du coulombmètre",
            "Fin d'alarme du coulombmètre",
            "Alarme d'alimentation à découpage",
            "Fin d'alarme d'alimentation à découpage",
            "Alarme de température du transformateur",
            "Fin d'alarme de température du transformateur",
            "Alarme de capteur de température et d'humidité",
            "Fin d'alarme de capteur de température et d'humidité",
            "Alarme de détection de gaz",
            "Fin d'alarme de détection de gaz",
            "Alarme de capteur d'inondation",
            "Rétablissement du capteur d'inondation",
            "Alarme de capteur sonore et de poussière",
            "Fin d'alarme de capteur sonore et de poussière",
            "Alarme de collecteur de données environnementales",
            "Rétablissement du collecteur de données environnementales",
            "Capot du détecteur ouvert",
            "Capot de détecteur rétabli",
            "Alarme de consultation",
            "Fin d'alarme de consultation",
            "Capot du relais sans fil/contact mural ouvert",
            "Capot du relais sans fil/contact mural rétabli",
            "Capot du répéteur sans fil ouvert",
            "Capot du répéteur sans fil rétabli",
            "Capot de la sirène sans fil ouvert",
            "Capot de la sirène sans fil rétabli",
            "Capot du clavier sans fil ouvert",
            "Capot du clavier sans fil rétabli",
            "Lecteur d'étiquettes sans fil saboté",
            "Capot de lecteur de tag sans fil rétabli",
            "Alarme médicale",
            "Fin d'alarme médicale",
            "Alarme anti-intrusion",
            "Fin d'alarme anti-intrusion",
            "Alarme incendie",
            "Fin d'alarme incendie",
            "Alarme de panique silencieuse",
            "Alarme sonore 24 h",
            "Fin d'alarme sonore 24 h",
            "Alarme d'expiration",
            "Fin d'alarme d'expiration",
            "Alarme de panique",
            "Alarme anti-intrusion",
            "Fin d'alarme anti-intrusion",
            "Alarme de périmètre",
            "Fin d'alarme de périmètre",
            "Alarme d'entrée/sortie",
            "Fin d'alarme d'entrée/sortie",
            "Alarme de fuite de gaz",
            "Fin d'alarme de fuite de gaz",
            "Alarme de zone interne",
            "Fin d'alarme de zone interne",
            "Alarme de choc 24 heures",
            "Fin d'alarme de choc 24 heures",
            "Alarme médicale de zone virtuelle",
            "Alarme d'entrée de contact de porte magnétique 1",
            "Alarme d'entrée de contact de porte magnétique 2",
            "Entrée de contact de porte magnétique sabotée 1",
            "Entrée de contact de porte magnétique sabotée 2",
            "Fin d'alarme d'entrée de contact de porte magnétique 1",
            "Fin d'alarme d'entrée de contact de porte magnétique 2",
            "Alarme anti-sabotage d'entrée de contact de porte magnétique restaurée 1",
            "Alarme anti-sabotage d'entrée de contact de porte magnétique restaurée 2",
            "Capot de l'appareil ouvert",
            "Capot de l'appareil rétabli",
            "Alarme 24 heures",
            "Fin d'alarme 24 heures",
            "Alarme d'entrée antisabotage de module relais",
            "Fin d'alarme d'entrée antisabotage de module relais",
            "Couvercle du transmetteur ouvert",
            "Couvercle du transmetteur rétabli",
            "Alarme de déplacement",
            "Alarme de déplacement rétablie",
            "Alarme d'abri",
            "Alarme d'abri rétablie",
            "Alarme confirmée",
            "Rétablissement d'alarme confirmé",
            "Détection d'intrusion",
            "Détection d'intrusion rétablie",
            "Alarme de franchissement de ligne",
            "Fin d'alarme de franchissement de ligne",
            "Détection d'entrée dans une zone",
            "Détection de sortie d'une zone",
            "Alarme de source d'incendie",
            "Alarme de source incendie restaurée",
            "Pré-alarme de température élevée",
            "Fin de préalarme de température élevée",
            "Alarme de haute température",
            "Fin d'alarme de température élevée",
            "Pré-alarme de température basse",
            "Fin de préalarme de température basse",
            "Alarme de basse température",
            "Fin d'alarme de température basse",
            "Cache du module de zone RS-485 ouvert",
            "Couvercle du module de zone RS-485 ouvert restauré",
            "Couvercle de la sirène filaire ouvert",
            "Couvercle de la sirène filaire ouvert rétabli",
            "Couvercle du module de sortie filaire ouvert",
            "Couvercle du module de sortie filaire ouvert rétabli",
            "Alarme de défaillance de zone",
            "Alarme de défaillance de zone rétablie",
            "Fin d'alarme de panique",
            "Fin d'alarme de panique silencieuse",
            ];
    }
    else if(major=="Operation"){
        minor=["all","guard", "unguard", "bypass", "duressAccess", "localReboot", "remoteReboot", "localUpgrade", "recoveryDefultParam", "outpulAlarm", "sirenOpen", "sirenClose", "modZoneConfig", "modAlarmoutConfig", "modAnalogConfig", "RS485Config", "phoneConfig", "addAdmin", "modAdminParam", "delAdmin", "addNetUser", "modNetUserParam", "delNetUser", "addOperator", "modOperatorPw", "delOperator", "addKeyPadUser", "delKeyPadUser", "remoteUserLogin", "remoteUserLogout", "remoteGuard", "remoteUnguard", "modHostConfig", "restoreBypass", "alarmOutOpen", "alarmOutClose", "modSubsystemParam", "groupBypass", "groupBypassRestore", "modGprsParam", "modNetReportParam", "modReportMode", "modGatewayParam", "transChanStart", "transChanStop", "remotePTZCtrl", "stayArm", "quickArm", "keyswitchArm", "keyswitckDisarm", "clearAlarm", "modFaultConfig", "modAlarmOutConfig", "searchExternalModule", "registerExternalModule", "closeKeypadAlarm", "mod3GConfig", "modPrintConfig", "SDCardFormat", "upgradeSubsystem", "planArmConfig", "phoneArm", "phoneStayArm", "phoneQuickArm", "phoneDisarm", "phoneClearAlarm", "whiteConfig", "timeTriggerConfig", "pictureConfig", "tamperConfig", "remoteKeypadUpgrade", "singlePartionArmORDisarm", "cardConfiguration", "cardAramORDisarm", "expendNetCenterConfig", "netCardConfig", "DDNSConfig", "RS485BusConfig", "RS485BusReRegistration", "remoteOpenElectricLock", "remoteCloseElectricLock", "localOpenElectricLock", "localCloseElectricLock", "openAlarmLamp", "closeAlarmLamp", "temporaryPassword", "oneKeyAwayArm", "oneKeyStayArm", "singleZoneArm", "singleZoneDisarm", "HIDDNSConfig", "remoteKeypadUpdata", "zoneAddDetector", "zoneDelDetector", "qureyDetectorSignal", "qureyDetectorBattery", "setDetectorGuard", "setDetectorUnguard", "setWifiParm", "voiceOpen", "voiceClose", "functionKeyEnable", "functionKeyDisable", "readCard", "localDeviceActive", "localFactoryDefault", "remoteFactoryDefault", "addWirelessOutputMod", "delWirelessOutputMod", "addWirelessRepeater", "delWirelessRepeater", "telListConfig", "searchRFSignal", "addWirelessSiren", "delWirelessSiren", "flowConfig", "addRemoter", "delRemoter", "addCard", "delCard", "enterProgramMode", "existProgramMode", "armWithFault", "entryDelay", "modArmConfig", "modCertificateStandard", "entryPaceTest", "exitPaceTest", "addNetOperator", "modNetOperator", "delNetOperator", "addNetInstaller", "modeNetInstaller", "delNetInstaller", "addManufacturer", "modManufacturer", "delManufacturer", "upgradeSuccessed", "upgradeFailed", "zoneDisabled", "modDetectorParam", "enterZoneTest", "exitZoneTest", "enterRfSigalTest", "exitRfSigalTest", "cardNoNotRegistered", "remoteStartRec", "remoteStopRec", "startVoiceTalk", "stopVoiceTalk", "remotePlayByFile", "remotePlayByTime", "remoteLockFile", "remoteUnlockFile", "remoteFormatHd", "remoteDownloadCfgFile", "remoteUploadCfgFile", "remoteDownloadRecFile", "remoteAddIpc", "remoteDelIpc", "remoteSetIpc", "remoteUpgrade", "addRelayModule", "delRelayModule", "addWallSwitch", "delWallSwitch", "addSmartPlug", "delSmartPlug", "modRelayModuleConfig", "modWallSwitchConfig", "modSmartPlugConfig", "sirenCfg", "repeaterCfg", "keypadCfg", "ezvizParamCfg", "emailCfg", "FTPCfg", "unlockUser", "cardReaderCfg", "remoteCfg", "UPNPCfg", "logExport", "debugLogEnabled", "debugLogExport", "securityLogAuditCfg", "addTransmitter", "delTransmitter", "transmitterCfg", "smokeDetectorReset", "addWiredZone", "delWiredZone", "entryWalkTest", "exitWalkTest", "repeaterForwardingRuleCfg", "debugLogDisabled", "modifyCustomMessage", "modifyCustomAudio", "addWiredRelay", "delWiredRelay", "addWiredSiren", "delWiredSiren", "enableInstaller", "disenableInstaller", "voiceTalkCfg", "delRS-485InputModule", "enrollRS-485InputModule", "RS-485AlarmInputModuleCfg", "RS-485AlarmInputModulelUpgrade", "pircamUpgrade", "qureyDetectorSignal-AHP", "qureyDetectorBattery-AHP", "modifyIPCCompress", "wifiSwitchStationMode", "wifiSwitchAPMode", "wiredOutputModuleRemoteUpgrade", "wiredOutputModuleCfg", "enrollRS485OutputModule", "delRS485OutputModule", "RS485ModuleScanStart"];
        text=[
            "Tous types",
            "Armement normal",
            "Désarmement normal",
            "Suspension",
            "Contrainte",
            "Redémarrage local",
            "Redémarrage à distance",
            "Mise à niveau locale",
            "Restaurer les paramètres par défaut",
            "Contrôle du relais/contact mural à distance",
            "Sirène : Activée",
            "Sirène : Désactivée",
            "Réglages zone",
            "Paramètres du relais/contact mural",
            "Modifier des paramètres de capteur",
            "Paramètres du bus RS-485",
            "Modifier des paramètres de numérotation",
            "Ajouter un administrateur",
            "Modifier un administrateur",
            "Supprimer un administrateur",
            "Ajouter un opérateur de DVR/NVR",
            "Modifier un opérateur de DVR/NVR",
            "Supprimer un opérateur de DVR/NVR",
            "Ajouter un opérateur de caméra",
            "Modifier un mot de passe d'opérateur de caméra",
            "Supprimer un mot de passe d'opérateur de caméra",
            "Ajouter un utilisateur de clavier/lecteur",
            "Supprimer l'utilisateur de clavier/lecteur",
            "Connexion à distance",
            "Déconnexion à distance",
            "Armement à distance",
            "Désarmement à distance",
            "Modifier les paramètres AX PRO",
            "Fin de suspension",
            "Activer une sortie",
            "Désactiver une sortie",
            "Modifier les paramètres de partition",
            "Suspension de groupe",
            "Fin de suspension de groupe",
            "Modifier des paramètres GPRS",
            "Modifier des paramètres de rapport réseau",
            "Modifier le mode de transfert",
            "Modifier des paramètres de contrôle d'accès",
            "Démarrer la transmission transparente",
            "Arrêter la transmission transparente",
            "Distant : Commande PTZ",
            "Armement en mode à domicile",
            "Armement rapide",
            "Armement par interrupteur à clé",
            "Désarmement par interrupteur à clé",
            "Effacement d'alarme",
            "Modifier les paramètres de panne du système",
            "Modifier les paramètres d'événement de relais/contact mural",
            "Recherche d'un module externe",
            "Réinscrire un module externe",
            "Désactiver les bips de clavier",
            "Modifier des paramètres mobiles",
            "Modifier les paramètres de l'imprimante",
            "Formater la carte SD",
            "Mettre à niveau une sous-carte",
            "Configuration de l'armement/du désarmement programmé",
            "Armement via SMS",
            "Armement en mode à domicile via SMS",
            "Armement rapide via SMS",
            "Désarmement via SMS",
            "Effacement d'alarme via SMS",
            "Paramètres de liste blanche",
            "Activer/désactiver la configuration des actions par programme",
            "Paramètres de capture",
            "Paramètres de sabotage de zone",
            "Distant : Mettre à niveau un clavier",
            "Armement/désarmement par zone individuelle",
            "Paramètres de carte",
            "Armer/désarmer par carte",
            "Paramètres de centre de réseau d'extension",
            "Paramètres NIC",
            "Paramètres DDNS",
            "Paramètres du bus RS-485",
            "Réinscription du bus RS-485",
            "Distant : Déverrouiller",
            "Distant : Verrouiller",
            "Local : Déverrouiller",
            "Local : Verrouiller",
            "Distant : Allumer l'éclairage stroboscopique",
            "Éteindre l'éclairage stroboscopique à distance",
            "Enregistrement d'opération par mot de passe temporaire",
            "Armement rapide en mode absence",
            "Armement rapide en mode à domicile",
            "Armement par zone individuelle",
            "Désarmement par zone individuelle",
            "Paramètres HiDDNS",
            "Distant : Mettre à niveau un clavier",
            "Ajouter un détecteur",
            "Supprimer un détecteur",
            "Vérifier la force du signal du détecteur sur la centrale AX PRO",
            "Vérifier la charge de batterie restante du détecteur sur la centrale AX PRO",
            "Armement du détecteur",
            "Désarmement du détecteur",
            "Paramètres Wi-Fi",
            "Son activé",
            "Muet",
            "Activer une touche de fonction du panneau",
            "Désactiver une touche de fonction du panneau",
            "Passer une tag de patrouille",
            "Activer un appareil à distance",
            "Restaurer les réglages d'usine localement",
            "Restaurer les réglages d'usine à distance",
            "Attribuer un module relais sans fil/contact mural",
            "Supprimer un module relais sans fil/contact mural",
            "Attribuer un répéteur sans fil",
            "Supprimer un répéteur sans fil",
            "Paramètres de numéro de téléphone mobile",
            "Vérification du signal RF",
            "Attribuer une sirène sans fil",
            "Supprimer une sirène sans fil",
            "Paramètres de limite de données cellulaires",
            "Ajouter un télécommande",
            "Supprimer un télécommande",
            "Attribuer une tag sans fil",
            "Supprimer une tag",
            "Le clavier est en mode programmation.",
            "Le clavier a quitté le mode de programmation.",
            "Armer avec défaut",
            "Début du délai de sortie",
            "Modifier les paramètres d'armement",
            "Modifier la norme du certificat",
            "Accéder au mode de test",
            "Quitter le mode Test de marche",
            "Ajouter un opérateur",
            "Modifier les informations sur l'opérateur",
            "Supprimer l'opérateur",
            "Ajouter un installateur",
            "Modifier les informations sur l'installateur",
            "Supprimer l'installateur",
            "Ajouter un fabricant",
            "Modifier les informations sur le fabricant",
            "Supprimer le fabricant",
            "Mise à niveau terminée",
            "Échec de la mise à niveau",
            "Zone désactivée",
            "Modifier les paramètres du détecteur",
            "Accéder au mode de test de zone",
            "Quitter le mode de test de zone",
            "Accéder au mode de test de la puissance du signal RF",
            "Quitter le mode de test de la puissance du signal RF",
            "Étiquette non enregistrée",
            "Distant : Démarrer l'enregistrement",
            "Distant : Arrêter l'enregistrement",
            "Démarrer audiobidirectionnelle",
            "Arrêter l'audio bidirectionnel",
            "Distant : lecture ou téléchargement par fichier",
            "Distant : Lecture par heure",
            "Distant : Verrouiller un fichier",
            "Distant : Déverrouiller le fichier",
            "Distant : Formater le disque dur",
            "Distant : Exporter des fichiers de configuration",
            "Distant : Importer des fichiers de configuration",
            "Distant : Exportation de fichier",
            "Ajouter une caméra réseau",
            "Supprimer une caméra réseau",
            "Modifier une caméra réseau",
            "Mise à niveau à distance",
            "Enrôler un module relais",
            "Supprimer le module relais",
            "Enrôler un interrupteur mural",
            "Supprimer l'interrupteur mural",
            "Enrôler la prise intelligente",
            "Supprimer la prise intelligente",
            "Paramètres de module relais",
            "Paramètres d'interrupteur mural",
            "Paramètres de prise intelligente",
            "Paramètres de la sirène",
            "Paramètres du répéteur",
            "Paramètres du pavé",
            "Paramètres de Hik-Connect",
            "Réglages courriel",
            "Paramètres FTP",
            "Déverrouiller un utilisateur verrouillé",
            "Paramètres du lecteur de balises",
            "Paramètres des clés électroniques",
            "Paramètres UPNP",
            "Exportation du journal",
            "Activer le journal de débogage",
            "Exporter le journal de débogage",
            "Paramètres d'audit des journaux de sécurité",
            "Attribuer un transmetteur",
            "Supprimer le transmetteur",
            "Paramètres du transmetteur",
            "Réinitialisation du détecteur de fumée",
            "Inscrire une zone câblée",
            "Supprimer une zone câblée",
            "Accéder au mode Test de marche",
            "Quitter le mode Test de marche",
            "Paramètres des règles de retransmission du répéteur",
            "Désactiver le journal de débogage",
            "Modifier le message personnalisé",
            "Modifier l'audio personnalisé",
            "Inscrire les sorties filaires",
            "Supprimer les sorties filaires",
            "Inscrire la sirène filaire",
            "Supprimer la sirène filaire",
            "Activer le programme d'installation",
            "Désactiver le programme d'installation",
            "Paramètres audio bidirectionnels",
            "Supprimer le module de zone RS-485",
            "Inscrire le module de zone RS-485",
            "Réglages des paramètres du module de zone RS-485",
            "Mise à niveau du module de zone RS-485",
            "Mise à niveau PIRCAM",
            "Vérifier la force du signal du détecteur sur la centrale AX Hybrid PRO",
            "Vérifier la charge de batterie restante du détecteur sur la centrale AX Hybrid PRO",
            "Réglages des paramètres vidéo de la caméra réseau",
            "Basculer le Wi-Fi en mode STATION",
            "Basculer le Wi-Fi en mode AP",
            "Mise à niveau à distance du module de sortie filaire",
            "Paramètres du module de sortie filaire",
            "Inscrire un module de sortie RS-485",
            "Supprimer un module de sortie RS-485",
            "Inscrire une analyse par module R"
        ];
    }
    else if(major=="Exception"){
        minor=["all","powerOn", "powerOff", "WDTReset", "lowBatteryVoltage", "ACLoss", "ACRestore", "RTCException", "netFailure", "netRestore", "telLineBroken", "telLineRestore", "expanderBusLoss", "expanderBusRestore", "keypadBusLoss", "keypadBusRestore", "sensorFailure", "sensorRestore", "RS485DisConnect", "RS485Connect", "batteryVoltageRestore", "GPRSAbnormal", "GPRSRestore", "3GRestore", "3GAbnormal", "SIMCardAbnormal", "SIMCardRestore", "illegalAccess", "DCDLost", "IPConflict", "IPCIPconflict", "MCURestart", "GprsMouleFault", "telephoneFault", "wifiAbnormal", "wifiRestore", "RFAbornal", "RFRestore", "detectorOnline", "detectorOffline", "detectorBatteryNormal", "detectorBatteryLow", "dataTrafficOverflow", "wirelessOutputModOffline", "wirelessOutputModOnline", "wirelessRepeaterOffline", "wirelessRepeaterOnline", "triggerOffline", "triggerOnline", "wirelessSirenOffline", "wirelessSirenOnline", "sirenLowPower", "sirenPowerRecovery", "ipcConnectRecovery", "ipcDisconnect", "sendMailFailed", "keyfobLowPower", "keyfobPowerRecovery", "detectorOvertime", "detectorOvertimeRecovery", "wSirenOvertime", "wSirenOvertimeRecovery", "wOutputOvertime", "wOutputOvertimeRecovery", "wRepeaterOvertime", "wRepeaterOvertimeRecovery", "rfJamming", "rfJammingRecovery", "batteryMiss", "batteryMissRecovery", "wiredNetAbnormal", "wiredNetRestore", "ARCUploadFailed", "ARCUploadRecovery", "wirelessKeypadOffline", "wirelessKeypadOnline", "wirelessCardReaderOffline", "wirelessCardReaderOnline", "keypadLowPower", "keypadLowPowerRecovery", "cardReaderLowPower", "cardReaderLowPowerRecovery", "wKeypadOvertime", "wKeypadOvertimeRecovery", "wCardReaderOvertime", "wCardReaderOvertimeRecovery", "ATSFailed", "ATSRecovery", "LANPathFailed", "LANPathRecovery", "mobileNetPathFailed", "mobileNetPathRecovery", "ARCUploadSuccessed", "repeaterLowPower", "repeaterLowPowerRecovery", "repeaterBatteryMiss", "repeaterBatteryMissRecovery", "repeaterACLoss", "repeaterACRestore", "relayModOffline", "relayModOnline", "wallSwitchOffline", "wallSwitchOnline", "smartPlugOffline", "smartPlugOnline", "relayModOvertime", "relayModOvertimeRecovery", "wallSwitchOvertime", "wallSwitchOvertimeRecovery", "smartPlugOvertime", "smartPlugOvertimeRecovery", "relayModOvervoltage", "relayModOvervoltageRecovery", "wallSwitchOvervoltage", "wallSwitchOvervoltageRecovery", "wallSwitchOvercurrent", "wallSwitchOvercurrentRecovery", "smartPlugOvervoltage", "smartPlugOvervoltageRecovery", "smartPlugOvercurrent", "smartPlugOvercurrentRecovery", "transmitterOffline", "transmitterOnline", "transmitterLowPower", "transmitterPowerRecovery", "transmitterOvertime", "transmitterOvertimeRecovery", "accelerometerFault", "accelerometerRecovery", "transmitterACLoss", "transmitterBatteryMiss", "networkChange", "powerDepletion", "keypadDisconnected", "keypadConnected", "transmitterOutputShortCircuit", "transmitterOutputShortCircuitRestored", "RS-485AlarmInputModuleConnected", "RS-485AlarmInputModuleDisconnected", "createSocketFailure", "transferDataFailure", "domainNameParseFailure", "mobileNetInitializeAbnormal", "mobileNetOperatingAbnormal", "mobileNetDialAbnormal", "mobileNetCallAbnormal", "mobileNetSMSAbnormal", "wifiInitializeAbnormal", "wifiConnectAbnormal", "wifiSwitchModeAbnormal", "detectorReportExceptionStatus", "wiredOutputModuleDisconnected", "wiredOutputModuleConnected", "netBroken"];
        text=[
            "Tous types",
            "Retour alimentation secteur",
            "Défaut alimentation secteur",
            "Réinitialisation WDT",
            "Batterie faible",
            "Alimentation secteur déconnectée",
            "Rétablissement du courant alternatif",
            "Erreur de l'horloge en temps réel (RTC)",
            "Réseau déconnecté",
            "Réseau connecté",
            "Ligne téléphonique déconnectée",
            "Ligne téléphonique connectée",
            "Extenseur de bus déconnecté",
            "Extenseur de bus connecté",
            "Extenseur de clavier déconnecté.",
            "Extenseur de clavier connecté.",
            "Panne du capteur du détecteur",
            "Panne du capteur du détecteur corrigée",
            "Bus RS-485 déconnecté",
            "Bus RS-485 connecté",
            "Rétablissement de la tension de la batterie",
            "Panne du GPRS",
            "Rétablissement GPRS",
            "Rétablissement du réseau 3G",
            "Panne du réseau 3G",
            "Erreur de la carte SIM",
            "Rétablissement de la carte SIM",
            "Connexion illégale",
            "MODEM déconnecté",
            "Adresse IP en conflit",
            "Adresse IP de caméra réseau en conflit",
            "Redémarrer MCU",
            "Panne du module GPRS",
            "Panne du module téléphonique",
            "Erreur du Wi-Fi",
            "Rétablissement du Wi-Fi",
            "Anomalie RF",
            "Rétablissement RF",
            "Détecteur connecté",
            "Détecteur déconnecté",
            "Batterie du détecteur OK",
            "Batterie du détecteur faible",
            "Données de réseau cellulaire en excès",
            "Relais sans fil/contact mural déconnecté",
            "Relais sans fil/contact mural connecté",
            "Répéteur sans fil déconnecté",
            "Répéteur sans fil connecté",
            "Relais/contact mural déconnecté",
            "Relais/contact mural connecté",
            "Sirène sans fil déconnecté",
            "Sirène sans fil connecté",
            "Batterie de la sirène faible",
            "Batterie de la sirène OK",
            "Caméra réseau connectée.",
            "Caméra réseau déconnectée.",
            "Échec d'envoi d'e-mail.",
            "Batterie du télécommande faible",
            "Batterie du télécommande faible rétablie",
            "Erreur de supervision du détecteur",
            "Supervision du détecteur rétablie",
            "Erreur de supervision de la sirène sans fil",
            "Supervision de la sirène sans fil rétablie",
            "Erreur de supervision du relais sans fil/contact mural",
            "Supervision du relais sans fil/contact mural rétablie",
            "Erreur de supervision du répéteur sans fil",
            "Supervision répéteur sans fil rétablie",
            "Panne RF",
            "Rétablissement RF",
            "Batterie déconnectée",
            "Fin de panne de batterie",
            "Panne du réseau filaire",
            "Réseau filaire rétabli",
            "Échec de communication ARC",
            "Communication ARC rétablie",
            "Clavier sans fil déconnecté",
            "Clavier sans fil connecté",
            "Lecteur de tag sans fil déconnecté",
            "Lecteur de tag sans fil connecté",
            "Batterie du clavier sans fil faible",
            "Batterie du clavier sans fil OK",
            "Batterie du lecteur de tag sans fil faible",
            "Batterie du lecteur de tag sans fil OK",
            "Échec de l'enregistrement du clavier sans fil",
            "Interrogation du clavier sans fil rétablie",
            "Échec d'interrogation du lecteur de tag sans fil",
            "Interrogation du lecteur de tag sans fil rétablie",
            "Échec ATS",
            "ATS restauré",
            "Échec de la voie réseau local",
            "Récupération de la voie réseau local",
            "Échec de la voie réseau mobile",
            "Récupération de la voie réseau mobile",
            "ARC transféré.",
            "Batterie du répéteur faible",
            "Batterie du répéteur OK",
            "Erreur de panne de batterie du répéteur",
            "Fin de panne de batterie du répéteur",
            "Alimentation secteur du répéteur déconnectée",
            "Alimentation secteur du répéteur rétablie",
            "Module relais déconnecté",
            "Module relais connecté",
            "Interrupteur mural déconnecté",
            "Interrupteur mural connecté",
            "Prise intelligente déconnectée",
            "Prise intelligente connectée",
            "Erreur de supervision de module relais",
            "Supervision de module relais rétablie",
            "Erreur de supervision d'interrupteur mural",
            "Supervision d'interrupteur mural rétablie",
            "Erreur de supervision de prise intelligente",
            "Supervision de prise intelligente rétablie",
            "Module relais en surtension/tension faible",
            "Tension du module relais rétablie",
            "Interrupteur mural en surtension/tension faible",
            "Tension d'interrupteur mural rétablie",
            "Interrupteur mural en surintensité",
            "Courant d'interrupteur mural rétabli",
            "Prise intelligente en surtension/tension faible",
            "Tension de prise intelligente rétablie",
            "Prise intelligente en surintensité",
            "Courant de prise intelligente rétabli",
            "Transmetteur déconnecté",
            "Transmetteur connecté",
            "Batterie faible du transmetteur",
            "Batterie du transmetteur OK",
            "Défaillance de surveillance du transmetteur",
            "Surveillance du transmetteur rétablie",
            "Défaillance de l'accéléromètre",
            "Accéléromètre OK",
            "Alimentation secteur déconnectée",
            "Batterie déconnectée",
            "Changement réseau",
            "Épuisement de l'énergie",
            "Clavier saboté",
            "Clavier connecté",
            "Court-circuit de sortie de puissance",
            "Court-circuit de sortie d'alimentation restauré",
            "Module de zone RS-485 connecté",
            "Module de zone RS-485 déconnecté",
            "Échec de la création du socket.",
            "La transmission des données a échoué.",
            "La résolution du nom de domaine a échoué.",
            "Initialisation du réseau mobile anormale",
            "Fonctionnement anormal du réseau mobile",
            "Accès Internet commuté anormal sur le réseau mobile",
            "Appel anormal depuis le réseau mobile",
            "Envoi de SMS anormal depuis le réseau mobile",
            "Initialisation Wi-Fi anormale",
            "Connexion Wi-Fi anormale",
            "Changement de mode Wi-Fi anormal",
            "État anormal du signalement du détecteur",
            "Module de sortie filaire déconnecté",
            "Module de sortie filaire connecté",
            "Internet déconnecté"
        ];
    }
    else if(major=="Event"){
        minor=["all","SDKSchool", "selfTimeSchool", "insertSubsystem", "pullOutSubsystem", "autoArm", "autoDisarm", "triggerOn", "triggerOff", "autoArmFailed", "autoDisarmFailed", "triggerOnFailed", "triggerOffFailed", "mandatoryAlarm", "insetUSB", "pulloutUSB", "keyPADlocked", "lateRemind", "keyPADunlocked", "timeSynchronization", "armFailed", "ARCStart", "localCardReaderLock", "localCardReaderUnLock", "wirelessCardReaderLock", "wirelessCardReaderUnlock", "devLoginEzviz", "devLogoutEzviz", "externalProbeConnected", "externalProbeDisconnected", "appUserEnterArea", "appUserExitArea"];
        text=[
            "Tous types",
            "Synchronisation SDK",
            "Synchronisation de l'heure",
            "Sous-carte enfichable",
            "Retirer une sous-carte",
            "Armement automatique",
            "Désarmement automatique",
            "Activer le relais/contact mural par programme",
            "Désactiver le relais/contact mural par programme",
            "Échec de l'armement automatique",
            "Échec de désarmement automatique",
            "Échec d'activation du relais/contact mural",
            "Échec de désactivation du relais/contact mural",
            "Armement forcé",
            "Lecteur flash USB enfichable",
            "Retirer USB",
            "Verrouiller le clavier",
            "Retard de désarmement",
            "Déverrouiller le clavier",
            "Synchro. heure",
            "Échec d'armement",
            "ARC connecté.",
            "Lecteur de tag verrouillé",
            "Lecteur de tag déverrouillé",
            "Verrouiller le lecteur d'étiquettes",
            "Déverrouiller le lecteur d'étiquettes",
            "Connexion du dispositif à Hik-Connect",
            "Déconnexion du dispositif de Hik-Connect",
            "Module externe connecté",
            "Module externe déconnecté",
            "Entrée de l'utilisateur de l'application dans la zone désignée",
            "Sortie de l'utilisateur de l'application dans la zone désignée"

        ];
    }
    else if(major=="Mandatory"){
        minor.push("all");
        text.push("Tous types");
    }
    return [minor,text];
}
logsType();
var selectMajorType = document.getElementById('logp1');
selectMajorType.addEventListener('change', function(event) {
logsType();

});