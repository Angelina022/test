#include "client.h"
#include "database.h"

#include <cstdlib>

Client* get_client(const std::string& client_id)
{
    if (client_id.empty())
    {
        return nullptr;
    }

    const char* connection_string = std::getenv("DATABASE_URL");

    if (connection_string == nullptr)
    {
        return nullptr;
    }

    Database database(connection_string);

    if (!database.is_connected())
    {
        return nullptr;
    }

    return database.find_client(client_id);
}
