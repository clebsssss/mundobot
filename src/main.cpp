#include "Bot.hpp"
#include "Database/database.hpp"

int main() {
    Database database("data/mundo.db");

    try {       
        std::cout << "Banco de dados conectado com sucesso!\n";

        database.initialize();

        std::cout << "Banco de dados inicializado com sucesso!" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Erro no banco de dados: " << e.what() << std::endl;
        return 1;
    }

    const char* token = std::getenv("DISCORD_TOKEN");

    if (token == nullptr) {
        std::cerr << "Erro: token do Discord nao encontrado!" << std::endl;
        return 1;
    }

    Bot bot(token, database);

    bot.start();

    return 0;
}