#include "Commands.hpp"
#include "Database/database.hpp"
#include <vector>
#include <algorithm>

namespace commands {

    void ficha(const dpp::slashcommand_t& event, Database& database) {
        auto user_id = event.command.get_issuing_user().id;

        auto personagem = database.get_character(
             std::to_string(user_id)
         );

         if (!personagem.has_value()){
             event.reply("Você ainda não tem uma ficha!");
             return;
         }

         dpp::embed ficha;

         ficha.set_title(personagem->nome);

         switch (personagem->id)
         {
         case 1:
             ficha.set_color(0xfff600);
             break;
         case 2:
             ficha.set_color(0xc48f86);
             break;
         case 3:
             ficha.set_color(0x0147ab);
             break;
         case 4:
             ficha.set_color(0xfa8128);
             break;
         case 5:
             ficha.set_color(0xe2d4c1);
             break;
         case 6:
             ficha.set_color(0xc15c00);
             break;
         case 7:
             ficha.set_color(0xce8946);
             break;
         }

         ficha.set_image(personagem->imagem);

         ficha.set_description(
             "Saúde: " + std::to_string(personagem->saude_atual) + "/" +
         std::to_string(personagem->saude_max) + " | Aura: " + std::to_string(personagem->aura_atual)
         + "/" + std::to_string(personagem->aura_max) + " | Humanidade: " + std::to_string(personagem->humanidade_atual)
         + "/" + std::to_string(personagem->humanidade_max)
         );

         ficha.add_field("Força", std::to_string(personagem->forca), true);
         ficha.add_field("Robustez", std::to_string(personagem->robustez), true);
         ficha.add_field("Agilidade", std::to_string(personagem->agilidade), true);
         ficha.add_field("Sentidos", std::to_string(personagem->sentidos), true);
         ficha.add_field("Mente", std::to_string(personagem->mente), true);
         ficha.add_field("", "", false);
         ficha.add_field("```MILAGRES```", "```" + std::to_string(personagem->milagres) + "```", false);

         ficha.set_footer(
             dpp::embed_footer().set_text("Forma " + personagem->forma_atual)
         );

         event.reply(ficha);
    }

    void alt_saude(const dpp::slashcommand_t& event, Database& database){
        std::string operacao = std::get<std::string>(
            event.get_parameter("operacao")
        );
    
        int quantidade = static_cast<int>(
            std::get<int64_t>(event.get_parameter("quantidade"))
        );

        auto user_id = event.command.get_issuing_user().id;

        auto personagem = database.get_character(
        std::to_string(user_id)
        );

        if (!personagem.has_value()) {
            event.reply("Você não possui uma ficha cadastrada!");
            return;
        }

        if (quantidade <= 0) {
            event.reply("A quantidade precisa ser maior que zero!");
            return;
        }

        int nova_saude = personagem->saude_atual;

        if (operacao == "aumentar") {
            nova_saude += quantidade;
        }

        else if (operacao == "reduzir") {
            nova_saude -= quantidade;
        } else {
            event.reply("Operação inválida!");
            return;
        }

        if (nova_saude < 0) {
            nova_saude = 0;
        }

        database.update_saude(std::to_string(user_id), nova_saude);

        if (nova_saude == 0 && operacao == "reduzir") {
            event.reply("A Saúde chegou a 0. " + personagem->nome + " está morrendo!");
        } else {
            event.reply("Saúde de " + personagem->nome + " atualizada: " +
                        std::to_string(nova_saude) + "/" +
                        std::to_string(personagem->saude_max) + ".");
        }
    }

    void alt_aura(const dpp::slashcommand_t& event, Database& database){
        std::string operacao = std::get<std::string>(
            event.get_parameter("operacao")
        );
    
        int quantidade = static_cast<int>(
            std::get<int64_t>(event.get_parameter("quantidade"))
        );

        auto user_id = event.command.get_issuing_user().id;

        auto personagem = database.get_character(
        std::to_string(user_id)
        );

        if (!personagem.has_value()) {
            event.reply("Você não possui uma ficha cadastrada!");
            return;
        }

        if (quantidade <= 0) {
            event.reply("A quantidade precisa ser maior que zero!");
            return;
        }

        int nova_aura = personagem->aura_atual;

        if (operacao == "aumentar") {
            nova_aura += quantidade;
        } else if (operacao == "reduzir") {
            if (quantidade > personagem->aura_atual){
                event.reply("Você não tem essa quantidade de VA disponível.");
                return;
            }    

            nova_aura -= quantidade;
        } else {
            event.reply("Operação inválida!");
            return;
        }

        database.update_aura(std::to_string(user_id), nova_aura);

        event.reply("Aura de " + personagem->nome + " atualizada: " +
                        std::to_string(nova_aura) + "/" +
                        std::to_string(personagem->aura_max) + ".");
    }

    void alt_humanidade(const dpp::slashcommand_t& event, Database& database){
        std::string operacao = std::get<std::string>(
            event.get_parameter("operacao")
        );
    
        int quantidade = static_cast<int>(
            std::get<int64_t>(event.get_parameter("quantidade"))
        );

        auto user_id = event.command.get_issuing_user().id;

        auto personagem = database.get_character(
        std::to_string(user_id)
        );

        if (!personagem.has_value()) {
            event.reply("Você não possui uma ficha cadastrada!");
            return;
        }

        if (quantidade <= 0) {
            event.reply("A quantidade precisa ser maior que zero!");
            return;
        }

        int nova_humanidade = personagem->humanidade_atual;

        if (operacao == "aumentar") {
            nova_humanidade += quantidade;
        }

        else if (operacao == "reduzir") {
            nova_humanidade -= quantidade;
        } else {
            event.reply("Operação inválida!");
            return;
        }

        if (nova_humanidade < 0) {
            nova_humanidade = 0;
        }

        database.update_humanidade(std::to_string(user_id), nova_humanidade);

        if (nova_humanidade == 0 && operacao == "reduzir") {
            event.reply("A Humanidade chegou a 0. " + personagem->nome + ". Você não é mais humano.");
        } else {
            event.reply("Humanidade de " + personagem->nome + " atualizada: " +
                        std::to_string(nova_humanidade) + "/" +
                        std::to_string(personagem->humanidade_max) + ".");
        }
    }

    void levante(const dpp::slashcommand_t& event, Database& database){
        auto user_id = event.command.get_issuing_user().id;

        auto personagem = database.get_character(
        std::to_string(user_id)
        );

        if (!personagem.has_value()) {
            event.reply("Você não possui uma ficha cadastrada!");
            return;
        }

        int humanidade_atual = personagem->humanidade_atual;
        int humanidade_max = personagem->humanidade_max - 10;

        std::string mensagem;

        if (humanidade_max <= 0){
            humanidade_atual = 0;
            humanidade_max = 0;
            database.update_levante(std::to_string(user_id), humanidade_atual, humanidade_max);
            event.reply("A Humanidade de " + personagem->nome + " chegou a 0. Você levanta. Mas você não é mais humano.");
            return;
        }

        if (humanidade_atual > humanidade_max){
            humanidade_atual = humanidade_max;
        }

        
        database.update_levante(std::to_string(user_id), humanidade_atual, humanidade_max);

        if (humanidade_atual != 0) {
            event.reply("Seu corpo é refeito. Os impulsos te consomem. Humanidade de " + personagem->nome + " atualizada: " +
                        std::to_string(humanidade_atual) + "/" +
                        std::to_string(humanidade_max) + ".");
        }
    }

    void forma_bestial(const dpp::slashcommand_t& event, Database& database){
        auto user_id = event.command.get_issuing_user().id;

        auto personagem = database.get_character(
        std::to_string(user_id)
        );

        if (!personagem.has_value()) {
            event.reply("Você não possui uma ficha cadastrada!");
            return;
        }   

        if (personagem->forma_atual == "normal"){
            if (personagem->humanidade_atual < 5){
                event.reply("Você não tem Humanidade o suficiente.");
                return;
            } else {
                int nova_saude = personagem->saude_atual + 20;
                int nova_aura = personagem->aura_atual + 20;
                int nova_humanidade = personagem->humanidade_atual - 5;

                if (nova_humanidade == 0){
                    event.reply("Você assume a forma bestial. Mas é a última coisa que você faz. Você não é mais humano.");
                    database.update_humanidade(std::to_string(user_id), nova_humanidade);
                    return;
                }

                database.update_aura(std::to_string(user_id), nova_aura);
                database.update_humanidade(std::to_string(user_id), nova_humanidade);
                database.update_saude(std::to_string(user_id), nova_saude);
                database.update_forma(std::to_string(user_id), "bestial");

                event.reply("Os impulsos te preenchem. Seu corpo muda. A besta surge.\n+20 de Saúde Temporária.\n+20 de Aura temporária.\n-5 de Humanidade.\nPerca todos os talentos da sua forma normal.");
            }
        } else {
            int nova_saude = personagem->saude_atual - 20;
            int nova_aura = personagem->aura_atual - 20;
            
            if (nova_saude <= 0){
                nova_saude = 1;
            } 

            if (nova_aura < 0){
                nova_aura = 0;
            }

            database.update_aura(std::to_string(user_id), nova_aura);
            database.update_saude(std::to_string(user_id), nova_saude);
            database.update_forma(std::to_string(user_id), "normal");

            event.reply("Os impulsos se esvaem. Seu corpo retorna ao normal. Perde a Saúde e Aura temporárias.");
        }
    }

    void manter_forma_bestial(const dpp::slashcommand_t& event, Database& database){
        auto user_id = event.command.get_issuing_user().id;

        auto personagem = database.get_character(
        std::to_string(user_id)
        );

        if (!personagem.has_value()) {
            event.reply("Você não possui uma ficha cadastrada!");
            return;
        }   

        if (personagem->forma_atual == "normal"){
            event.reply("Você não está na forma bestial.");
            return;
        }

        if (personagem->aura_atual < 2){
            event.reply("Você não tem aura o suficiente para manter. Os impulsos se esvaem. Seu corpo retorna ao normal. Perde a Saúde e Aura temporárias.");
            int nova_saude = personagem->saude_atual - 20;
            int nova_aura = personagem->aura_atual - 20;
            
            if (nova_saude <= 0){
                nova_saude = 1;
            } 

            if (nova_aura < 0){
                nova_aura = 0;
            }

            database.update_aura(std::to_string(user_id), nova_aura);
            database.update_saude(std::to_string(user_id), nova_saude);
            database.update_forma(std::to_string(user_id), "normal");

        } else {
            int nova_aura = personagem->aura_atual - 2;
            database.update_aura(std::to_string(user_id), nova_aura);
            event.reply("Gastou 2 de Aura para manter a forma bestial. " + std::to_string(nova_aura) + "/" + std::to_string(personagem->aura_max));
        }


        
    }

    void r(const dpp::slashcommand_t& event){
        int quantidade = 1;

        int faces = static_cast<int>(
            std::get<int64_t>(event.get_parameter("faces"))
        );
        
        auto parametroQuantidade = event.get_parameter("quantidade");

        if (std::holds_alternative<int64_t>(parametroQuantidade)) {
            quantidade = static_cast<int>(
                std::get<int64_t>(parametroQuantidade)
            );
        }

        if (quantidade <= 0 || faces <= 0){
            event.reply("Insira um número válido (apenas positivos)!");
            return;
        }

        std::vector<int> resultados;

        for (int i = 1; i <= quantidade; i++)
        {
            resultados.push_back(roll_dice(faces));
        }

        auto parametroExtra = event.get_parameter("extra");

        int extra = 0;

        if (std::holds_alternative<int64_t>(parametroExtra)) {
            extra = static_cast<int>(
                std::get<int64_t>(parametroExtra)
            );
        }

        std::string resposta = "Rolando " + std::to_string(quantidade) + "d" + std::to_string(faces);

        if (extra < 0){
            resposta += " - " + std::to_string(extra * (-1));
        } else if (extra > 0){
            resposta += " + " + std::to_string(extra);
        }

        resposta += ":\n[";

        auto it = resultados.begin();

        int total = 0;

        while (it != resultados.end()){
            resposta += std::to_string(*it);
            total += *it;
            
            ++it;

            if (it != resultados.end()){
                resposta += ", ";
            }
        }

        total += extra;

        resposta += "] = **" + std::to_string(total) + "**."; 
        event.reply(resposta);
    }

    void inventario(const dpp::slashcommand_t& event, Database& database){
        auto user_id = event.command.get_issuing_user().id;

        auto personagem = database.get_character(
        std::to_string(user_id)
        );

        if (!personagem.has_value()) {
            event.reply("Você não possui uma ficha cadastrada!");
            return;
        }

        auto itens = database.get_itens(
            std::to_string(user_id)
            );
    
        if (itens.empty()) {
            event.reply("Seu inventário está vazio!");
            return;
        }
        
        std::string resposta;

        for (const auto& item : itens)
        {
            resposta += "**" + std::to_string(item.item_id) + ". " + item.nome + "**:\n" + item.desc + "\n\n";
        }

        event.reply(resposta);
    }

    void talentos(const dpp::slashcommand_t& event, Database& database){
        auto user_id = event.command.get_issuing_user().id;

        auto personagem = database.get_character(
        std::to_string(user_id)
        );

        if (!personagem.has_value()) {
            event.reply("Você não possui uma ficha cadastrada!");
            return;
        }

        std::vector<Talento> talentos;

        bool parametro = false;

        auto parametroTeste = event.get_parameter("arex");

        if (std::holds_alternative<bool>(parametroTeste)) {
            parametro = std::get<bool>(parametroTeste);
        }

        std::cout << parametro;

        if (personagem->forma_atual == "bestial" and personagem->id != 7){
            talentos = database.get_talentos_bestiais(
                std::to_string(user_id)
                );
        } else if (parametro){
            talentos = database.get_talentos_arex(
                std::to_string(user_id)
                );
        } else {
            talentos = database.get_talentos_pessoais(
                std::to_string(user_id)
                );
        }
        
    
        if (talentos.empty()) {
            event.reply("Você ainda não tem talentos cadastrados!");
            return;
        }
        
        dpp::embed embed;

        embed.set_title("Talentos de " + personagem->nome);
        
        switch (personagem->id)
         {
         case 1:
             embed.set_color(0xfff600);
             break;
         case 2:
             embed.set_color(0xc48f86);
             break;
         case 3:
             embed.set_color(0x0147ab);
             break;
         case 4:
             embed.set_color(0xfa8128);
             break;
         case 5:
             embed.set_color(0xe2d4c1);
             break;
         case 6:
             embed.set_color(0xc15c00);
             break;
         case 7:
             embed.set_color(0xce8946);
             break;
         }

        for (const auto& talento : talentos) {
            embed.add_field(
                std::to_string(talento.talento_id) + ". " +
                talento.marcadores + " " + talento.nome,
                talento.efeito,
                false
            );
        }

        embed.set_footer(
            dpp::embed_footer().set_text("Forma " + personagem->forma_atual)
        );

        event.reply(dpp::message().add_embed(embed));
    }

    void usar_talento(const dpp::slashcommand_t& event, Database& database){
        auto user_id = event.command.get_issuing_user().id;

        auto personagem = database.get_character(
            std::to_string(user_id)
        );

        if (!personagem.has_value()){
            event.reply("Você ainda não tem uma ficha!");
            return;
        }

        int id_do_talento = static_cast<int>(
            std::get<int64_t>(event.get_parameter("id"))
        );

        std::string marcador;

        if (personagem->forma_atual == "bestial"){
            marcador = "bestial";
        } else {
            marcador = "pessoal";
            auto parametroMarcador = event.get_parameter("marcador");

            if (std::holds_alternative<std::string>(parametroMarcador)) {
                marcador = std::get<std::string>(parametroMarcador);
            }
        }

        auto talento = database.get_talento(
            std::to_string(user_id), id_do_talento, marcador
        );
    
        if (!talento.has_value()) {
            event.reply("Nenhum talento encontrado com esse ID para esse personagem.");
            return;
        }

        bool morrendo = false;
        bool desumano = false;

        std::string resposta = personagem->nome + " usou **[" + talento->nome + "]**.\n\n";

        if (personagem->saude_atual < talento->custo_de_saude) {
            event.reply("Você não tem Saúde o suficiente para usar.");
            return;
        }
        
        if (personagem->aura_atual < talento->custo_de_aura) {
            event.reply("Você não tem Aura o suficiente para usar.");
            return;
        }
        
        if (personagem->humanidade_atual < talento->custo_de_humanidade) {
            event.reply("Você não tem Humanidade o suficiente para usar.");
            return;
        }

        if (talento->custo_de_saude > 0){
            int nova_saude = personagem->saude_atual - talento->custo_de_saude;
            if (nova_saude == 0){ morrendo = true; }

            database.update_saude(std::to_string(user_id), nova_saude);

            resposta += "Gastou " + std::to_string(talento->custo_de_saude) + " de Saúde.\n\n";
        }

        if (talento->custo_de_aura > 0){
            int nova_aura = personagem->aura_atual - talento->custo_de_aura;
            
            database.update_aura(std::to_string(user_id), nova_aura);

            resposta += "Gastou " + std::to_string(talento->custo_de_aura) + " de Aura.\n\n";
        }

        if (talento->custo_de_humanidade > 0){
            int nova_humanidade = personagem->humanidade_atual - talento->custo_de_humanidade;
            if (nova_humanidade == 0){ desumano = true; }
            
            database.update_humanidade(std::to_string(user_id), nova_humanidade);

            resposta += "Gastou " + std::to_string(talento->custo_de_humanidade) + " de Humanidade.\n\n";
        }

        if (morrendo){
            resposta += "Você consegue usar. Mas está *morrendo*.\n\n";
        }

        if (desumano){
            resposta += "Você consegue usar. Mas é a última coisa que você faz. Você não é mais humano.\n\n";
        }

        if (talento->teste_de != ""){
            std::string atributo = talento->teste_de;
            int quantidade = 1;
            if (atributo == "Força"){
                quantidade += personagem->forca;
            } else if (atributo == "Robustez"){
                quantidade += personagem->robustez;
            } else if (atributo == "Agilidade"){
                quantidade += personagem->agilidade;
            } else if (atributo == "Sentidos"){
                quantidade += personagem->sentidos;
            } else if (atributo == "Mente"){
                quantidade += personagem->mente;
            }

            std::vector<int> resultados;
            bool atributo_negativo = false;

            if (quantidade == 0){
                quantidade = 2;
                atributo_negativo = true;
            } else if (quantidade == -1){
                quantidade = 3;
                atributo_negativo = true;
            }

            for (int i = 1; i <= quantidade; i++)
            {
                resultados.push_back(roll_dice(20));
            }
    
            resposta += "Teste de **" + atributo +
            "**. Rolando " + std::to_string(quantidade) + "d20";
    
            if (talento->bonus > 0){
                resposta += " + " + std::to_string(talento->bonus);
            }
    
            resposta += ":\n[";
    
            auto it = resultados.begin();
    
            int maior = *it;
            int menor = *it;
    
            while (it != resultados.end()){
                resposta += std::to_string(*it);
                
                if (maior < *it){ maior = *it; }
                if (menor > *it){ menor = *it; }
                
                ++it;
    
                if (it != resultados.end()){
                    resposta += ", ";
                }
            }
            
            if (talento->bonus > 0){
                resposta += "] = ";
                if (atributo_negativo){
                    resposta += std::to_string(menor);
                } else {
                    resposta += std::to_string(maior);
                }

                resposta += " + " + std::to_string(talento->bonus)
                + " = **";
                if (atributo_negativo){
                    resposta += std::to_string(menor + talento->bonus);
                } else {
                    resposta += std::to_string(maior + talento->bonus);
                }

                resposta += "**.";

            } else {
                resposta += "] = **";
                if (atributo_negativo){
                    resposta += std::to_string(menor);
                } else {
                    resposta += std::to_string(maior);
                }
                
                resposta += "**."; 
            }

             
        }

        event.reply(resposta);
    }

    void teste(const dpp::slashcommand_t& event, Database& database){
        auto user_id = event.command.get_issuing_user().id;

        auto personagem = database.get_character(std::to_string(user_id));

        if (!personagem.has_value()){
            event.reply("Você não possui uma ficha cadastrada!");
            return;
        }

        std::string atributo = std::get<std::string>(event.get_parameter("atributo"));
        int atributo_valor;

        if (atributo == "Força"){
            atributo_valor = personagem->forca;
        } else if (atributo == "Robustez"){
            atributo_valor = personagem->robustez;
        } else if (atributo == "Agilidade"){
            atributo_valor = personagem->agilidade;
        } else if (atributo == "Sentidos"){
            atributo_valor = personagem->sentidos;
        } else if (atributo == "Mente"){
            atributo_valor = personagem->mente;
        }

        auto parametroVantagem = event.get_parameter("vantagem");

        int vantagem = 0;

        if (std::holds_alternative<int64_t>(parametroVantagem)) {
            vantagem = static_cast<int>(
                std::get<int64_t>(parametroVantagem)
            );
        }

        auto parametroDesvantagem = event.get_parameter("desvantagem");

        int desvantagem = 0;

        if (std::holds_alternative<int64_t>(parametroDesvantagem)) {
            desvantagem = static_cast<int>(
                std::get<int64_t>(parametroDesvantagem)
            );
        }

        auto parametroBonus = event.get_parameter("bonus");

        int bonus = 0;

        if (std::holds_alternative<int64_t>(parametroBonus)) {
            bonus = static_cast<int>(
                std::get<int64_t>(parametroBonus)
            );
        }

        auto parametroPenalidade = event.get_parameter("penalidade");

        int penalidade = 0;

        if (std::holds_alternative<int64_t>(parametroPenalidade)) {
            penalidade = static_cast<int>(
                std::get<int64_t>(parametroPenalidade)
            );
        }

        atributo_valor += vantagem - desvantagem;

        std::string resposta = "Rolando um teste de " + atributo + ", valor " + std::to_string(atributo_valor);

        if (atributo_valor < 0){
            resposta += ". Escolhendo o pior valor. Rolando " + std::to_string((atributo_valor * -1) + 1) + "d20";
            if (penalidade > 0){
                resposta += " - " + std::to_string(penalidade * (-1));
            }
            if (bonus > 0){
                resposta += " +" + std::to_string(bonus);
            } 
        } else {
            resposta += ". Rolando " + std::to_string(atributo_valor + 1) + "d20";
            if (penalidade > 0){
                resposta += " - " + std::to_string(penalidade);
            }
            if (bonus > 0){
                resposta += " +" + std::to_string(bonus);
            } 
        }

        resposta += ":\n[";

        std::vector<int> resultados;

        if (atributo_valor < 0){
            for (int i = 1; i <= ((atributo_valor * -1) + 1); i++)
            {
                resultados.push_back(roll_dice(20));
            }
        } else {
            for (int i = 1; i <= (atributo_valor + 1); i++)
            {
                resultados.push_back(roll_dice(20));
            }
        }

        int valorFinal;

        auto it = resultados.begin();

        if (atributo_valor < 0){
            int menor = *it;
            while (it != resultados.end()){
                resposta += std::to_string(*it);
                if (*it < menor){
                    menor = *it;
                }
                
                ++it;
    
                if (it != resultados.end()){
                    resposta += ", ";
                }
            }

            valorFinal = menor;
        } else {
            int maior = *it;
            while (it != resultados.end()){
                resposta += std::to_string(*it);
                if (*it > maior){
                    maior = *it;
                }
                
                ++it;
    
                if (it != resultados.end()){
                    resposta += ", ";
                }
            }

            valorFinal = maior;
        }
        

        valorFinal += bonus - penalidade;

        resposta += "] = **" + std::to_string(valorFinal) + "**."; 
        event.reply(resposta);
    }

    void milagre(const dpp::slashcommand_t& event, Database& database){
        auto user_id = event.command.get_issuing_user().id;

        auto personagem = database.get_character(std::to_string(user_id));

        if (!personagem.has_value()){
            event.reply("Você não possui uma ficha cadastrada!");
            return;
        }

        int milagres = personagem->milagres;
        
        if (milagres == 0){
            event.reply("Você não tem nenhum Milagre. Ninguém está vindo te salvar.");
            return;
        }

        database.reduzir_milagre(std::to_string(user_id));

        std::string resposta = personagem->nome + " usou um **Milagre**!\n\nRolando um d100:\n";
        
        int valor = roll_dice(100);

        resposta += "[**" + std::to_string(valor) + "**]. ";
        if (valor <= 20){
            resposta += "O Milagre é dissipado.";
        } else if(valor <= 99){
            resposta += "O Milagre se manifesta em sua plenitude. O curso natural das coisas é alterado.";
        } else {
            resposta += "O epítome de um Milagre. O mais próximo que se pode chegar de um éter. Potencial para eventos beirando a improbabilidade. O Mundo lhe agraciou.";
        }
        event.reply(resposta);
    }

    void metamorfose(const dpp::slashcommand_t& event, Database& database) {
        auto user_id = event.command.get_issuing_user().id;
        std::string player_id = std::to_string(user_id);
    
        auto personagem = database.get_character(player_id);
    
        if (!personagem.has_value()) {
            event.reply("Você não possui uma ficha cadastrada!");
            return;
        }
    
        auto talento = database.get_talento(player_id, 1, "arex");
    
        if (!talento.has_value()) {
            event.reply("Você não possui o talento Metamorfose.");
            return;
        }
    
        int forca = static_cast<int>(std::get<int64_t>(event.get_parameter("força")));
        int robustez = static_cast<int>(std::get<int64_t>(event.get_parameter("robustez")));
        int agilidade = static_cast<int>(std::get<int64_t>(event.get_parameter("agilidade")));
        int sentidos = static_cast<int>(std::get<int64_t>(event.get_parameter("sentidos")));
        int mente = static_cast<int>(std::get<int64_t>(event.get_parameter("mente")));
    
        if (forca < -2 || forca > 4 ||
            robustez < -2 || robustez > 4 ||
            agilidade < -2 || agilidade > 4 ||
            sentidos < -2 || sentidos > 4 ||
            mente < -2 || mente > 4) {
    
            event.reply("Cada atributo deve estar entre -2 e 4.");
            return;
        }
    
        int soma_original =
            personagem->forca +
            personagem->robustez +
            personagem->agilidade +
            personagem->sentidos +
            personagem->mente;
    
        int soma_nova =
            forca + robustez + agilidade + sentidos + mente;
    
        if (soma_original != soma_nova) {
            event.reply("A soma dos atributos não pode ser alterada!");
            return;
        }
    
        if (personagem->aura_atual < 4) {
            event.reply("Você não possui Aura suficiente para realizar a Metamorfose. São necessários 4 de VA.");
            return;
        }
    
        if (!database.metamorfose(player_id, forca, robustez, agilidade, sentidos, mente)) {
            event.reply("Não foi possível realizar a Metamorfose. Tente novamente.");
            return;
        }
    
        std::string resposta =
            "**Metamorfose realizada!**\n\n"
            "Força: " + std::to_string(forca) + "\n" +
            "Robustez: " + std::to_string(robustez) + "\n" +
            "Agilidade: " + std::to_string(agilidade) + "\n" +
            "Sentidos: " + std::to_string(sentidos) + "\n" +
            "Mente: " + std::to_string(mente) + "\n\n"
            "Gastou 4 de Aura.";
    
        event.reply(resposta);
    }

}

