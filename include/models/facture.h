#ifndef FACTURE_H
#define FACTURE_H
#include "cms.h"
using namespace std;
typedef struct tag_DETECTOR_FACTURE
{
    string serial = "";     // Serial number of the detector
    string status = "";     // Status of the detector (e.g., active, inactive)
    string type = "";       // Type of the detector (e.g., smoke, motion)
    string install_date = ""; // Installation date of the detector
    string update = "";     // Last update date of the detector
    struct tag_DETECTOR_FACTURE *next = nullptr; // Pointer to the next detector in the list
} DETECTOR_FACTURE;

typedef struct tag_AXPRO_FACTURE
{
    string id_client = "";  // Client ID associated with the AXPRO system
    string serial = "";     // Serial number of the AXPRO system
    string status = "";     // Status of the AXPRO system
    string install_date = ""; // Installation date of the AXPRO system
    string update = "";     // Last update date of the AXPRO system
    DETECTOR_FACTURE *detectors = nullptr; // Pointer to the list of detectors associated with this AXPRO system
    struct tag_AXPRO_FACTURE *next = nullptr; // Pointer to the next AXPRO system in the list
} AXPRO_FACTURE;

int getDetectorsFacture(const LONG lLoginID,DETECTOR_FACTURE *detector);
bool DB_INSERT_DETECTORS_FACTURE(Device *device,DETECTOR_FACTURE *detector);
#endif // !FACTURE_H