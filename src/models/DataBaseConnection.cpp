#include"../include/models/DataBaseConnection.h"
DataBase::DataBase(): con(get_driver_instance()->connect(HOSTNAME, USER, PASSWD))
{
    con->setSchema("DB");
}