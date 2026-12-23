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

Client* Database::find_client(const std::string& client_id)
{
    if (!is_connected() || client_id.empty())
    {
        return nullptr;
    }

    const char* values[] = { client_id.c_str() };

    PGresult* result = PQexecParams(
        connection,
        "SELECT client_id, client_name, client_type, active "
        "FROM clients WHERE client_id = $1",
        1,
        nullptr,
        values,
        nullptr,
        nullptr,
        0
    );

    if (PQresultStatus(result) != PGRES_TUPLES_OK)
    {
        PQclear(result);
        return nullptr;
    }

    if (PQntuples(result) == 0)
    {
        PQclear(result);
        return nullptr;
    }

    if (PQgetvalue(result, 0, 3) == std::string("f"))
    {
        PQclear(result);
        return nullptr;
    }

    Client* client = new Client();

    client->client_id = PQgetvalue(result, 0, 0);
    client->client_name = PQgetvalue(result, 0, 1);
    client->client_type = PQgetvalue(result, 0, 2);
    client->active = true;

    PQclear(result);

    return client;
}
