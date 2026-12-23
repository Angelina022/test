#include "client.h"

Client* get_client(const std::string& client_id)
{
    // Проверяем, что идентификатор не пустой
    if (client_id.empty())
    {
        return nullptr;
    }

    // Пока создаём тестового клиента
    Client* client = new Client();

    client->client_id = client_id;
    client->client_name = "Test Client";
    client->client_type = "registered";
    client->active = true;

    return client;
}
