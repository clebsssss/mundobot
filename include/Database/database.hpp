#pragma once

#include <sqlite3.h>
#include <vector>
#include <string>
#include <optional>

struct Character {
    int id;
    std::string nome;
    int saude_max;
    int saude_atual;
    int aura_max;
    int aura_atual;
    int humanidade_max;
    int humanidade_atual;

    int forca;
    int robustez;
    int agilidade;
    int sentidos;
    int mente;

    std::string forma_atual;
    std::string imagem;

    int milagres;
};

struct Item {
    int item_id;
    std::string nome;
    std::string desc;
};

struct Talento {
    int talento_id;
    std::string marcadores;
    std::string nome;
    std::string efeito;
    
    std::string teste_de;
    int bonus;
    int custo_de_saude;
    int custo_de_aura;
    int custo_de_humanidade;
};

class Database {
    private:
    sqlite3* db = nullptr;

    public:
    Database(const std::string& path);
    ~Database();

    std::optional<Character> get_character(const std::string& player_id);
    std::vector<Item> get_itens(const std::string& player_id);
    std::vector<Talento> get_talentos_pessoais(const std::string& player_id);
    std::vector<Talento> get_talentos_arex(const std::string& player_id);
    std::vector<Talento> get_talentos_bestiais(const std::string& player_id);
    std::optional<Talento> get_talento(const std::string& player_id, int id_talento, std::string marcador);

    void initialize();

    void update_saude(const std::string& player_id, int nova_saude);
    void update_humanidade(const std::string& player_id, int nova_humanidade);
    void update_aura(const std::string& player_id, int nova_aura);
    void update_levante(
        const std::string& player_id, int nova_humanidade_atual, int nova_humanidade_max
    );
    void update_forma(const std::string& player_id, std::string forma);
    void adicionar_item(const std::string& player_id, std::string nome_do_item, std::string desc_do_item);
    bool remover_item(int item_id);
    void reduzir_milagre(const std::string& player_id);
    bool metamorfose(
        const std::string& player_id,
        int forca,
        int robustez,
        int agilidade,
        int sentidos,
        int mente
    );
};

