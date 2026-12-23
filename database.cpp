#include "database.h"
#include <iostream>

Database::Database(const std::string& connection_string)
{
    connection = PQconnectdb(connection_string.c_str());

    if (PQstatus(connection) != CONNECTION_OK)
    {
        std::cerr << "Database connection failed: "
                  << PQerrorMessage(connection) << std::endl;
    }
}

Database::~Database()
{
    if (connection != nullptr)
    {
        PQfinish(connection);
    }
}

bool Database::is_connected() const
{
    return connection != nullptr &&
           PQstatus(connection) == CONNECTION_OK;
}
