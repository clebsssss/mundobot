#pragma once

#include <dpp/dpp.h>
#include "Database/database.hpp"
#include "Dice.hpp"

namespace commands {
    void r(const dpp::slashcommand_t& event);
    void ficha(const dpp::slashcommand_t& event, Database& database);
    void alt_aura(const dpp::slashcommand_t& event, Database& database);
    void alt_saude(const dpp::slashcommand_t& event, Database& database);
    void alt_humanidade(const dpp::slashcommand_t& event, Database& database);
    void levante(const dpp::slashcommand_t& event, Database& database);
    void forma_bestial(const dpp::slashcommand_t& event, Database& database);
    void manter_forma_bestial(const dpp::slashcommand_t& event, Database& database);
    void inventario(const dpp::slashcommand_t& event, Database& database);
    void talentos(const dpp::slashcommand_t& event, Database& database);
    void usar_talento(const dpp::slashcommand_t& event, Database& database);
    void teste(const dpp::slashcommand_t& event, Database& database);
    void milagre(const dpp::slashcommand_t& event, Database& database);
    void metamorfose(const dpp::slashcommand_t& event, Database& database);
}