#pragma once

#include <string>
#include <libpq-fe.h>

class Database
{
private:
    PGconn* connection;

public:
    Database(const std::string& connection_string);
    ~Database();

    bool is_connected() const;
};
