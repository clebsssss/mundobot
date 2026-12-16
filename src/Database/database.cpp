#include "Database/database.hpp"
#include <stdexcept>

Database::Database(const std::string& path){
    int resultado = sqlite3_open(path.c_str(), &db);

    if (resultado != SQLITE_OK){
        std::string erro = sqlite3_errmsg(db);
        sqlite3_close(db);
        db = nullptr;

        throw std::runtime_error(erro);
    }
}

Database::~Database(){
    if (db != nullptr) {
        sqlite3_close(db);
    }
}

void Database::initialize(){
    char* erro = nullptr;

    const char* sql = R"(
        CREATE TABLE IF NOT EXISTS characters (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            player_id TEXT NOT NULL UNIQUE,
            nome TEXT NOT NULL,

            saude_max INTEGER NOT NULL,
            saude_atual INTEGER NOT NULL,

            aura_max INTEGER NOT NULL,
            aura_atual INTEGER NOT NULL,

            humanidade_max INTEGER NOT NULL,
            humanidade_atual INTEGER NOT NULL,

            força INTEGER NOT NULL,
            robustez INTEGER NOT NULL,
            agilidade INTEGER NOT NULL,
            sentidos INTEGER NOT NULL,
            mente INTEGER NOT NULL,

            forma_atual TEXT NOT NULL DEFAULT 'normal',
            imagem TEXT,
            milagres INTEGER NOT NULL DEFAULT 0
        );

        PRAGMA foreign_keys = ON;

        CREATE TABLE IF NOT EXISTS inventario (
            item_id INTEGER PRIMARY KEY AUTOINCREMENT,
            character_id INTEGER NOT NULL,

            nome TEXT NOT NULL,
            descricao TEXT NOT NULL,

            FOREIGN KEY (character_id) REFERENCES characters(id)
        );

        CREATE TABLE IF NOT EXISTS talentos_pessoais (
            character_id INTEGER NOT NULL,
            talento_id INTEGER NOT NULL,
            marcadores TEXT NOT NULL,
            nome TEXT NOT NULL,
            efeito TEXT NOT NULL,

            teste_de TEXT,
            bonus_de INTEGER,

            custo_de_saude INTEGER NOT NULL DEFAULT 0,
            custo_de_aura INTEGER NOT NULL DEFAULT 0,
            custo_de_humanidade INTENGER NOT NULL DEFAULT 0,

            PRIMARY KEY (character_id, talento_id),
            FOREIGN KEY (character_id) REFERENCES characters(id)
        ); 

        

        CREATE TABLE IF NOT EXISTS talentos_arex (
            character_id INTEGER NOT NULL,
            talento_id INTEGER NOT NULL,
            marcadores TEXT NOT NULL,
            nome TEXT NOT NULL,
            efeito TEXT NOT NULL,

            teste_de TEXT,
            bonus_de INTEGER,

            custo_de_saude INTEGER NOT NULL DEFAULT 0,
            custo_de_aura INTEGER NOT NULL DEFAULT 0,
            custo_de_humanidade INTENGER NOT NULL DEFAULT 0,

            PRIMARY KEY (character_id, talento_id),
            FOREIGN KEY (character_id) REFERENCES characters(id)
        ); 

        CREATE TABLE IF NOT EXISTS talentos_bestiais (
            character_id INTEGER NOT NULL,
            talento_id INTEGER NOT NULL,
            marcadores TEXT NOT NULL,
            nome TEXT NOT NULL,
            efeito TEXT NOT NULL,

            teste_de TEXT,
            bonus_de INTEGER,

            custo_de_saude INTEGER NOT NULL DEFAULT 0,
            custo_de_aura INTEGER NOT NULL DEFAULT 0,
            custo_de_humanidade INTENGER NOT NULL DEFAULT 0,

            PRIMARY KEY (character_id, talento_id),
            FOREIGN KEY (character_id) REFERENCES characters(id)
        ); 
    )";

    int resultado = sqlite3_exec(
        db,
        sql,
        nullptr,
        nullptr,
        &erro
    );

    if (resultado != SQLITE_OK){
        std::string mensagem (erro);
        sqlite3_free(erro);

        throw std::runtime_error(mensagem);
    }
}

std::optional<Character> Database::get_character(const std::string& player_id) {
    sqlite3_stmt* stmt = nullptr;

    const char* sql = "SELECT * FROM characters WHERE player_id = ?;";

    int resultado = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &stmt,
        nullptr
    );

    if (resultado != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    sqlite3_bind_text(stmt, 1, player_id.c_str(), -1, SQLITE_TRANSIENT);

    resultado = sqlite3_step(stmt);

    if (resultado == SQLITE_ROW) {
        Character personagem;

        personagem.id = sqlite3_column_int(stmt, 0);

        personagem.nome = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));

        personagem.saude_max = sqlite3_column_int(stmt, 3);
        personagem.saude_atual = sqlite3_column_int(stmt, 4);

        personagem.aura_max = sqlite3_column_int(stmt, 5);
        personagem.aura_atual = sqlite3_column_int(stmt, 6);

        personagem.humanidade_max = sqlite3_column_int(stmt, 7);
        personagem.humanidade_atual = sqlite3_column_int(stmt, 8);

        personagem.forca = sqlite3_column_int(stmt, 9);
        personagem.robustez = sqlite3_column_int(stmt, 10);
        personagem.agilidade = sqlite3_column_int(stmt, 11);
        personagem.sentidos = sqlite3_column_int(stmt, 12);
        personagem.mente = sqlite3_column_int(stmt, 13);

        personagem.forma_atual = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 14));
        personagem.imagem = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 15));

        personagem.milagres = sqlite3_column_int(stmt, 16);

        sqlite3_finalize(stmt);
        return personagem;
    }

    sqlite3_finalize(stmt);

    if (resultado == SQLITE_DONE) {
        return std::nullopt;
    }

    throw std::runtime_error(sqlite3_errmsg(db));
}

std::vector<Item> Database::get_itens(const std::string& player_id){
    sqlite3_stmt* stmt = nullptr;
    std::vector<Item> itens;

    const char* sql = "SELECT inventario.item_id, inventario.nome, inventario.descricao "
                      "FROM inventario "
                      "JOIN characters ON inventario.character_id = characters.id "
                      "WHERE characters.player_id = ?;";

    int resultado = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    if (resultado != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    sqlite3_bind_text(stmt, 1, player_id.c_str(), -1, SQLITE_TRANSIENT);

    while ((resultado = sqlite3_step(stmt)) == SQLITE_ROW) {
        Item item;

        item.item_id = sqlite3_column_int(stmt, 0);
        item.nome = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        item.desc = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));

        itens.push_back(item);
    }

    sqlite3_finalize(stmt);

    return itens;
}

std::vector<Talento> Database::get_talentos_pessoais(const std::string& player_id){
    sqlite3_stmt* stmt = nullptr;
    std::vector<Talento> talentos;

    const char* sql = "SELECT talentos_pessoais.talento_id, talentos_pessoais.marcadores, talentos_pessoais.nome, talentos_pessoais.efeito "
                      "FROM talentos_pessoais "
                      "JOIN characters ON talentos_pessoais.character_id = characters.id "
                      "WHERE characters.player_id = ?;";

    int resultado = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    if (resultado != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    sqlite3_bind_text(stmt, 1, player_id.c_str(), -1, SQLITE_TRANSIENT);

    while ((resultado = sqlite3_step(stmt)) == SQLITE_ROW) {
        Talento talento;

        talento.talento_id = sqlite3_column_int(stmt, 0);
        talento.marcadores = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        talento.nome = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        talento.efeito = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));

        talentos.push_back(talento);
    }

    sqlite3_finalize(stmt);

    return talentos;
}

std::vector<Talento> Database::get_talentos_bestiais(const std::string& player_id){
    sqlite3_stmt* stmt = nullptr;
    std::vector<Talento> talentos;

    const char* sql = "SELECT talentos_bestiais.talento_id, talentos_bestiais.marcadores, talentos_bestiais.nome, talentos_bestiais.efeito "
                      "FROM talentos_bestiais "
                      "JOIN characters ON talentos_bestiais.character_id = characters.id "
                      "WHERE characters.player_id = ?;";

    int resultado = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    if (resultado != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    sqlite3_bind_text(stmt, 1, player_id.c_str(), -1, SQLITE_TRANSIENT);

    while ((resultado = sqlite3_step(stmt)) == SQLITE_ROW) {
        Talento talento;

        talento.talento_id = sqlite3_column_int(stmt, 0);
        talento.marcadores = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        talento.nome = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        talento.efeito = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));

        talentos.push_back(talento);
    }

    sqlite3_finalize(stmt);

    return talentos;
}

std::vector<Talento> Database::get_talentos_arex(const std::string& player_id){
    sqlite3_stmt* stmt = nullptr;
    std::vector<Talento> talentos;

    const char* sql = "SELECT talentos_arex.talento_id, talentos_arex.marcadores, talentos_arex.nome, talentos_arex.efeito "
                      "FROM talentos_arex "
                      "JOIN characters ON talentos_arex.character_id = characters.id "
                      "WHERE characters.player_id = ?;";

    int resultado = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    if (resultado != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    sqlite3_bind_text(stmt, 1, player_id.c_str(), -1, SQLITE_TRANSIENT);

    while ((resultado = sqlite3_step(stmt)) == SQLITE_ROW) {
        Talento talento;

        talento.talento_id = sqlite3_column_int(stmt, 0);
        talento.marcadores = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        talento.nome = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        talento.efeito = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));

        talentos.push_back(talento);
    }

    sqlite3_finalize(stmt);

    return talentos;
}

std::optional<Talento> Database::get_talento(const std::string& player_id, int id_talento, std::string marcador){
    sqlite3_stmt* stmt = nullptr;

    const char* tabela = nullptr;

    if (marcador == "pessoal") {
        tabela = "talentos_pessoais";
    } else if (marcador == "arex") {
        tabela = "talentos_arex";
    } else if (marcador == "bestial") {
        tabela = "talentos_bestiais";
    } else {
        throw std::invalid_argument("marcador de talento inválido.");
    }
    
    std::string sql =
        "SELECT nome, teste_de, bonus_de, custo_de_saude, custo_de_aura, custo_de_humanidade "
        "FROM " + std::string(tabela) + " "
        "WHERE character_id = ("
            "SELECT id FROM characters WHERE player_id = ?"
        ") "
        "AND talento_id = ?;";

    int resultado = sqlite3_prepare_v2(
        db,
        sql.c_str(),
        -1,
        &stmt,
        nullptr
    );

    if (resultado != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db));
    }


    sqlite3_bind_text(stmt, 1, player_id.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, id_talento);
    

    resultado = sqlite3_step(stmt);

    if (resultado == SQLITE_ROW) {
        Talento talento;

        talento.nome = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));

        const unsigned char* teste = sqlite3_column_text(stmt, 1);

        if (teste != nullptr) {
            talento.teste_de = reinterpret_cast<const char*>(teste);
        } else {
            talento.teste_de = "";
        }

        talento.bonus = sqlite3_column_int(stmt, 2);
        talento.custo_de_saude = sqlite3_column_int(stmt, 3);
        talento.custo_de_aura = sqlite3_column_int(stmt, 4);
        talento.custo_de_humanidade = sqlite3_column_int(stmt, 5);

        
        sqlite3_finalize(stmt);
        return talento;
    }

    sqlite3_finalize(stmt);

    if (resultado == SQLITE_DONE) {
        return std::nullopt;
    }

    throw std::runtime_error(sqlite3_errmsg(db));
}

void Database::update_saude(const std::string& player_id, int nova_saude){
    sqlite3_stmt* stmt = nullptr;

    const char* sql = "UPDATE characters SET saude_atual = ? WHERE player_id = ?;";

    int resultado = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &stmt,
        nullptr
    );

    if (resultado != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    sqlite3_bind_int(stmt, 1, nova_saude);
    sqlite3_bind_text(stmt, 2, player_id.c_str(), -1, SQLITE_TRANSIENT);

    resultado = sqlite3_step(stmt);

    if (resultado != SQLITE_DONE) {
        std::string erro = sqlite3_errmsg(db);
        sqlite3_finalize(stmt);
        throw std::runtime_error(erro);
    }

    sqlite3_finalize(stmt);
}

void Database::update_aura(const std::string& player_id, int nova_aura){
    sqlite3_stmt* stmt = nullptr;

    const char* sql = "UPDATE characters SET aura_atual = ? WHERE player_id = ?;";

    int resultado = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &stmt,
        nullptr
    );

    if (resultado != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    sqlite3_bind_int(stmt, 1, nova_aura);
    sqlite3_bind_text(stmt, 2, player_id.c_str(), -1, SQLITE_TRANSIENT);

    resultado = sqlite3_step(stmt);

    if (resultado != SQLITE_DONE) {
        std::string erro = sqlite3_errmsg(db);
        sqlite3_finalize(stmt);
        throw std::runtime_error(erro);
    }

    sqlite3_finalize(stmt);
}

void Database::update_humanidade(const std::string& player_id, int nova_humanidade){
    sqlite3_stmt* stmt = nullptr;

    const char* sql = "UPDATE characters SET humanidade_atual = ? WHERE player_id = ?;";

    int resultado = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &stmt,
        nullptr
    );

    if (resultado != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    sqlite3_bind_int(stmt, 1, nova_humanidade);
    sqlite3_bind_text(stmt, 2, player_id.c_str(), -1, SQLITE_TRANSIENT);

    resultado = sqlite3_step(stmt);

    if (resultado != SQLITE_DONE) {
        std::string erro = sqlite3_errmsg(db);
        sqlite3_finalize(stmt);
        throw std::runtime_error(erro);
    }

    sqlite3_finalize(stmt);
}

void Database::update_levante(const std::string& player_id, int nova_humanidade_atual, int nova_humanidade_max){
    sqlite3_stmt* stmt = nullptr;

    const char* sql = "UPDATE characters SET humanidade_max = ? WHERE player_id = ?;";

    int resultado = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &stmt,
        nullptr
    );

    if (resultado != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    sqlite3_bind_int(stmt, 1, nova_humanidade_max);
    sqlite3_bind_text(stmt, 2, player_id.c_str(), -1, SQLITE_TRANSIENT);

    resultado = sqlite3_step(stmt);

    if (resultado != SQLITE_DONE) {
        std::string erro = sqlite3_errmsg(db);
        sqlite3_finalize(stmt);
        throw std::runtime_error(erro);
    }

    sqlite3_finalize(stmt);

    update_humanidade(player_id, nova_humanidade_atual);
}

void Database::update_forma(const std::string& player_id, const std::string forma){
    sqlite3_stmt* stmt = nullptr;

    const char* sql = "UPDATE characters SET forma_atual = ? WHERE player_id = ?;";

    int resultado = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &stmt,
        nullptr
    );

    if (resultado != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    sqlite3_bind_text(stmt, 1, forma.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, player_id.c_str(), -1, SQLITE_TRANSIENT);

    resultado = sqlite3_step(stmt);

    if (resultado != SQLITE_DONE) {
        std::string erro = sqlite3_errmsg(db);
        sqlite3_finalize(stmt);
        throw std::runtime_error(erro);
    }

    sqlite3_finalize(stmt);
}

void Database::reduzir_milagre(const std::string& player_id){
    const char* sql = R"(
        UPDATE characters
        SET milagres = milagres - 1
        WHERE player_id = ? AND milagres > 0;
    )";

    sqlite3_stmt* stmt;

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, player_id.c_str(), -1, SQLITE_TRANSIENT);

    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
}

bool Database::metamorfose(
    const std::string& player_id,
    int forca,
    int robustez,
    int agilidade,
    int sentidos,
    int mente
) {
    if (forca < -2 || forca > 4 ||
        robustez < -2 || robustez > 4 ||
        agilidade < -2 || agilidade > 4 ||
        sentidos < -2 || sentidos > 4 ||
        mente < -2 || mente > 4) {
        return false;
    }

    if (sqlite3_exec(db, "BEGIN IMMEDIATE;", nullptr, nullptr, nullptr) != SQLITE_OK) {
        return false;
    }

    auto rollback = [&]() {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    };

    const char* sql_select = R"(
        SELECT id, "força", robustez, agilidade, sentidos, mente, aura_atual
        FROM characters
        WHERE player_id = ?;
    )";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql_select, -1, &stmt, nullptr) != SQLITE_OK) {
        return rollback();
    }

    sqlite3_bind_text(stmt, 1, player_id.c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_ROW) {
        sqlite3_finalize(stmt);
        return rollback();
    }

    int character_id = sqlite3_column_int(stmt, 0);

    int soma_original =
        sqlite3_column_int(stmt, 1) +
        sqlite3_column_int(stmt, 2) +
        sqlite3_column_int(stmt, 3) +
        sqlite3_column_int(stmt, 4) +
        sqlite3_column_int(stmt, 5);

    int aura = sqlite3_column_int(stmt, 6);

    sqlite3_finalize(stmt);

    int soma_nova = forca + robustez + agilidade + sentidos + mente;

    if (soma_original != soma_nova || aura < 4) {
        return rollback();
    }

    const char* sql_update = R"(
        UPDATE characters
        SET "força" = ?,
            robustez = ?,
            agilidade = ?,
            sentidos = ?,
            mente = ?,
            aura_atual = aura_atual - 4
        WHERE id = ? AND aura_atual >= 4;
    )";

    if (sqlite3_prepare_v2(db, sql_update, -1, &stmt, nullptr) != SQLITE_OK) {
        return rollback();
    }

    sqlite3_bind_int(stmt, 1, forca);
    sqlite3_bind_int(stmt, 2, robustez);
    sqlite3_bind_int(stmt, 3, agilidade);
    sqlite3_bind_int(stmt, 4, sentidos);
    sqlite3_bind_int(stmt, 5, mente);
    sqlite3_bind_int(stmt, 6, character_id);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        sqlite3_finalize(stmt);
        return rollback();
    }

    int alteracoes = sqlite3_changes(db);

    sqlite3_finalize(stmt);

    if (alteracoes != 1) {
        return rollback();
    }

    if (sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr) != SQLITE_OK) {
        return rollback();
    }

    return true;
}


