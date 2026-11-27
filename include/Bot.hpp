#include <dpp/dpp.h>
#include <iostream>
#include "Database/database.hpp"

class Bot {
    private:
    dpp::cluster client;
    Database& database;

    void register_event();
    void register_command();

    public:
    Bot (const char* t, Database& db);
    void start();
};