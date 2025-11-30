#pragma once
#include <future>
#include <stdio.h> 
#include <iostream> 
#include <unistd.h>
/**/
#include <cppconn/driver.h>
#include <cppconn/exception.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
/***/
#define HOSTNAME "tcp://62.210.181.123:3306"
#define USER "useraxpro" // the function "mysql_real_connect" is looking for a char datatype,
#define PASSWD "#user5axpro#!!" // without the quotes they're just an int.
#define DB "EAGLE_Master"
class DataBase
{
public:
    std::unique_ptr <sql::Connection> con;
    DataBase();
};
