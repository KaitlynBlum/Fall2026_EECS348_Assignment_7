// ============================================================================
// Program: EECS Database Assignment 7
// Description: Creates separate copies of the five MySQL tables and runs the
//              12 required queries using an object-oriented C++ class.
// Tables: Course7, Enrollment7, Faculty7, Offering7, Student7
//
// Requires: MySQL Connector/C++ (classic JDBC API)
// Compile/link instructions depend on your installed Connector/C++ version.
// code source: Chat GPT
// ============================================================================

#include <iostream>
#include <iomanip>
#include <memory>
#include <string>
#include <vector>
#include <stdexcept>

#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/driver.h>
#include <cppconn/connection.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
#include <cppconn/resultset.h>
#include <cppconn/resultset_metadata.h>

class DatabaseAssignment7
{
private:
    sql::mysql::MySQL_Driver* driver;
    std::unique_ptr<sql::Connection> connection;

    // Connects to MySQL. Change these values to match your MySQL setup.
    void connectToDatabase()
    {
        driver = sql::mysql::get_mysql_driver_instance();

        connection.reset(driver->connect(
            "tcp://127.0.0.1:3306",
            "root",
            "YOUR_MYSQL_PASSWORD"
        ));

        // Change assignment7_db to the database you created in MySQL.
        connection->setSchema("assignment7_db");
    }

    // Removes the assignment tables first so the program can be run again.
    // The order avoids problems if foreign keys are added later.
    void dropOldTables()
    {
        std::unique_ptr<sql::Statement> statement(connection->createStatement());

        statement->execute("DROP TABLE IF EXISTS Enrollment7");
        statement->execute("DROP TABLE IF EXISTS Offering7");
        statement->execute("DROP TABLE IF EXISTS Faculty7");
        statement->execute("DROP TABLE IF EXISTS Student7");
        statement->execute("DROP TABLE IF EXISTS Course7");
    }

    // Creates all five tables. Column definitions match the supplied SQL files.
    void createTables()
    {
        std::unique_ptr<sql::Statement> statement(connection->createStatement());

        statement->execute(
            "CREATE TABLE Course7 ("
            "CourseNo CHAR(6), "
            "CrsDesc VARCHAR(50), "
            "CrsUnits INTEGER, "
            "PRIMARY KEY (CourseNo))"
        );

        statement->execute(
            "CREATE TABLE Student7 ("
            "StdNo CHAR(11), "
            "StdFirstName VARCHAR(50), "
            "StdLastName VARCHAR(50), "
            "StdCity VARCHAR(50), "
            "StdState CHAR(2), "
            "StdZip CHAR(10), "
            "StdMajor CHAR(6), "
            "StdClass CHAR(6), "
            "StdGPA DECIMAL(3,2) DEFAULT 0, "
            "PRIMARY KEY (StdNo))"
        );

        statement->execute(
            "CREATE TABLE Faculty7 ("
            "FacNo CHAR(11), "
            "FacFirstName VARCHAR(30), "
            "FacLastName VARCHAR(30), "
            "FacCity VARCHAR(30), "
            "FacState CHAR(2), "
            "FacDept CHAR(10), "
            "FacRank CHAR(4), "