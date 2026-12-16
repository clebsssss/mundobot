#include "Bot.hpp"
#include "Commands.hpp"
#include <vector>

Bot::Bot(const char* t, Database& db)
    : client(t), database(db){

}

void Bot::start(){
    client.on_log(dpp::utility::cout_logger());

    register_event();

    client.on_ready([this](const dpp::ready_t& event) {
        if (dpp::run_once<struct register_bot_commands>()) {
            std::cout << "MundoBot conectado ao Discord!" << std::endl;

            register_command();
        }
    });

    client.start(dpp::st_wait);
}



void Bot::register_event(){
    client.on_slashcommand([this](const dpp::slashcommand_t&event){
        std::string command = event.command.get_command_name();
        if (command == "ficha"){
            commands::ficha(event, database);
        }
        if (command == "alt-saude"){
            commands::alt_saude(event, database);
        }
        if (command == "alt-aura"){
            commands::alt_aura(event, database);
        }
        if (command == "alt-humanidade"){
            commands::alt_humanidade(event, database);
        }
        if (command == "levante"){
            commands::levante(event, database);
        }

        if (command == "forma-bestial"){
            commands::forma_bestial(event, database);
        }

        if (command == "manter-forma-bestial"){
            commands::manter_forma_bestial(event, database);
        }

        if (command == "r"){
            commands::r(event);
        }

        if (command == "inventario"){
            commands::inventario(event, database);
        }

        if (command == "usar-talento"){
            commands::usar_talento(event, database);
        }

        if (command == "talentos"){
            commands::talentos(event, database);
        }

        if (command == "teste"){
            commands::teste(event, database);
        }

        if (command == "milagre"){
            commands::milagre(event, database);
        }
    });
}

void Bot::register_command(){
    dpp::slashcommand ficha("ficha", "Mostra a ficha do personagem.", client.me.id);
    dpp::slashcommand alt_saude("alt-saude", "Altera a Saúde do Personagem.", client.me.id);
    dpp::slashcommand alt_aura("alt-aura", "Altera a Aura do Personagem.", client.me.id);
    dpp::slashcommand alt_humanidade("alt-humanidade", "Altera a Humanidade do Personagem.", client.me.id);
    
    dpp::command_option operacao(
        dpp::co_string,
        "operacao",
        "Escolha entre aumentar ou reduzir.",
        true
    );
    
    operacao.add_choice(
        dpp::command_option_choice("Aumentar", "aumentar")
    );
    
    operacao.add_choice(
        dpp::command_option_choice("Reduzir", "reduzir")
    );
    
    alt_saude.add_option(operacao);
    alt_aura.add_option(operacao);
    alt_humanidade.add_option(operacao);

    alt_saude.add_option(
        dpp::command_option(
            dpp::co_integer,
            "quantidade",
            "Quantidade a alterar.",
            true
        )
    );

    alt_aura.add_option(
        dpp::command_option(
            dpp::co_integer,
            "quantidade",
            "Quantidade a alterar.",
            true
        )
    );

    alt_humanidade.add_option(
        dpp::command_option(
            dpp::co_integer,
            "quantidade",
            "Quantidade a alterar.",
            true
        )
    );

    dpp::slashcommand levante("levante", "Aplica o Levante na ficha de personagem.", client.me.id);

    dpp::slashcommand forma_bestial("forma-bestial", "Ativa a forma bestial.", client.me.id);

    dpp::slashcommand manter_forma_bestial("manter-forma-bestial", "Mantém a forma bestial.", client.me.id);

    dpp::slashcommand r("r", "Rola o dadinho.", client.me.id);

    r.add_option(
        dpp::command_option(
            dpp::co_integer,
            "faces",
            "quantas faces os dados vão ter.",
            true
        )
    );

    r.add_option(
        dpp::command_option(
            dpp::co_integer,
            "quantidade",
            "quantos dados vão ser rolados.",
            false
        )
    );

    r.add_option(
        dpp::command_option(
            dpp::co_integer,
            "extra",
            "valor de bônus ou penalidade.",
            false
        )
    );

    dpp::slashcommand inventario("inventario", "Exibe o inventário do personagem.", client.me.id);

    dpp::slashcommand usar_talento("usar-talento", "Usa um talento.", client.me.id);

    usar_talento.add_option(
        dpp::command_option(
            dpp::co_integer,
            "id",
            "id do talento.",
            true
        )
    );

    dpp::command_option marcador(
        dpp::co_string,
        "marcador",
        "Escolha o marcador de talento.",
        false
    );
    
    marcador.add_choice(
        dpp::command_option_choice("Pessoal", "pessoal")
    );
    
    marcador.add_choice(
        dpp::command_option_choice("Arex", "arex")
    );

    usar_talento.add_option(marcador);

    dpp::slashcommand talentos("talentos", "Mostra os talentos do personagem.", client.me.id);

    talentos.add_option(
        dpp::command_option(
            dpp::co_boolean,
            "arex",
            "Escolha se quer mostrar os talentos Arex.",
            false
        )
    );

    dpp::slashcommand teste("teste", "Realiza um teste de atributo.", client.me.id);

    dpp::command_option atributo(
        dpp::co_string,
        "atributo",
        "Escolha o atributo do teste.",
        true
    );
    
    atributo.add_choice(
        dpp::command_option_choice("Força", "Força")
    );
    
    atributo.add_choice(
        dpp::command_option_choice("Robustez", "Robustez")
    );

    atributo.add_choice(
        dpp::command_option_choice("Agilidade", "Agilidade")
    );

    atributo.add_choice(
        dpp::command_option_choice("Sentidos", "Sentidos")
    );

    atributo.add_choice(
        dpp::command_option_choice("Mente", "Mente")
    );

    teste.add_option(atributo);

    teste.add_option(
        dpp::command_option(
            dpp::co_integer,
            "vantagem",
            "vantagem para o teste (aumenta qntd de dados).",
            false
        )
    );

    teste.add_option(
        dpp::command_option(
            dpp::co_integer,
            "desvantagem",
            "desvantagem para o teste (reduz qntd de dados, insira o numero positivo).",
            false
        )
    );

    teste.add_option(
        dpp::command_option(
            dpp::co_integer,
            "bonus",
            "bônus para o teste (aumenta resultado final).",
            false
        )
    );

    teste.add_option(
        dpp::command_option(
            dpp::co_integer,
            "penalidade",
            "penalidade para o teste (reduz resultado final).",
            false
        )
    );

    dpp::slashcommand milagre("Milagre", "Manifesta um Milagre", client.me.id);

    dpp::slashcommand metamorfose("Metamorfose", "Usa a metamorfose para alterar atributos.", client.me.id);

    metamorfose.add_option(
        dpp::command_option(
            dpp::co_integer,
            "força",
            "o novo valor de força.",
            true
        )
    );

    metamorfose.add_option(
        dpp::command_option(
            dpp::co_integer,
            "robustez",
            "o novo valor de robustez.",
            true
        )
    );

    metamorfose.add_option(
        dpp::command_option(
            dpp::co_integer,
            "agilidade",
            "o novo valor de agilidade.",
            true
        )
    );

    metamorfose.add_option(
        dpp::command_option(
            dpp::co_integer,
            "sentidos",
            "o novo valor de sentidos.",
            true
        )
    );

    metamorfose.add_option(
        dpp::command_option(
            dpp::co_integer,
            "mente",
            "o novo valor de mente.",
            true
        )
    );

    std::vector<dpp::slashcommand> comandos;

    comandos.push_back(ficha);
    comandos.push_back(alt_saude);
    comandos.push_back(alt_aura);
    comandos.push_back(alt_humanidade);
    comandos.push_back(levante);
    comandos.push_back(forma_bestial);
    comandos.push_back(manter_forma_bestial);
    comandos.push_back(r);
    comandos.push_back(inventario);
    comandos.push_back(talentos);
    comandos.push_back(usar_talento);
    comandos.push_back(teste);
    comandos.push_back(milagre);
    comandos.push_back(metamorfose);

    client.guild_bulk_command_create(comandos, 1451054267849773252);
}

