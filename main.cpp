#include <iostream>
#include "client.h"

int main()
{
    Client* client = get_client("user123");

    if (client == nullptr)
    {
        std::cout << "Client not found" << std::endl;
    }
    else
    {
        std::cout << "Client ID: " << client->client_id << std::endl;
        std::cout << "Client name: " << client->client_name << std::endl;
        std::cout << "Client type: " << client->client_type << std::endl;

        delete client;
    }

    return 0;
}
