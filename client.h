#pragma once

#include <string>
#include <vector>

struct Client {
    std::string client_id;
    std::string client_name;

    std::string client_type;
    // registered или cimd

    std::vector<std::string> redirect_uris;
    std::vector<std::string> grant_types;
    std::vector<std::string> response_types;
    std::vector<std::string> scope;

    std::string token_endpoint_auth_method;

    bool active = true;

    std::string created_at;
    std::string updated_at;
};

// Получение данных клиента по его идентификатору
Client* get_client(const std::string& client_id);
