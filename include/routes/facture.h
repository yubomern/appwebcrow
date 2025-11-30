#ifndef FACTURE_ROUTE_H
#define FACTURE_ROUTE_H
using namespace std;
#include "../models/cms.h"
#include "../models/facture.h"

int GET_FACTURES(AXPRO_FACTURE *axpro);
int GET_CLIENT_FACTURE(AXPRO_FACTURE *axpro);
#endif // !FACTURE_ROUTE_H
