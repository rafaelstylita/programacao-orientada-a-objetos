#include <iostream> 
#include <vector>
#include <fstream> // Necessário para leitura e escrita de arquivos CSV
#include <sstream> // Usado para manipular strings como streams
#include <limits> // Usado para limpar buffer de entrada ao ler números

// Inclusão dos headers das classes usadas no sistema
#include "headers/pais.hpp"
#include "headers/modalidade.hpp"
#include "headers/medalha.hpp"
#include "headers/pessoa.hpp"
#include "headers/atleta.hpp"
#include "headers/treinador.hpp"

// Vetores globais que armazenam todos os objetos do sistema.
// Obs: em um sistema profissional isso ficaria em uma classe gerenciadora.
std::vector<Pais*> paises;
std::vector<Modalidade*> modalidades;
std::vector<Pessoa*> pessoas; // Aqui serão guardados tanto Atletas quanto Treinadores
std::vector<Medalha*> todasMedalhas;

// Função auxiliar que divide uma linha CSV em partes separadas por vírgulas
std::vector<std::string> splitCSVLine(const std::string& line) {
    std::vector<std::string> result;
    std::string current;
    std::istringstream iss(line); // Lê a string como se fosse um arquivo
    while (std::getline(iss, current, ',')) { // Captura texto até a próxima vírgula
        result.push_back(current);
    }
    return result;
}

// Procura um país pelo seu código, retornando ponteiro ou nullptr
Pais* findPaisByCodigo(const std::string& codigo) {
    for (Pais* p : paises) {
        if (p->getCodigo() == codigo) {
            return p;
        }
    }
    return nullptr;
}

// Procura uma modalidade pelo código inteiro
Modalidade* findModalidadeByCodigo(int codigo) {
    for (Modalidade* m : modalidades) {
        if (m->getCodigo() == codigo) {
            return m;
        }
    }
    return nullptr;
}

// -------------------------------------------------------------------------
// Função principal de carregamento de dados.
// Ela lê todos os arquivos CSV, cria objetos e depois resolve relações
// (ex: medalha → modalidade, atleta → país, atleta → medalhas, etc.)
// -------------------------------------------------------------------------
void carregarDados() {
    std::cout << "Carregando dados..." << std::endl;

    // ------------ Carregar Paises ------------
    std::ifstream paisesFile("data/paises.csv");
    if (paisesFile.is_open()) {
        std::string line;
        while (std::getline(paisesFile, line)) { // Lê cada linha do CSV
            std::vector<std::string> parts = splitCSVLine(line);
            if (parts.size() == 2) { // codigo,nome
                paises.push_back(new Pais(parts[0], parts[1]));
            }
        }
        paisesFile.close();
    } else {
        // Arquivo ainda não existe → avisa e segue em frente
        std::cerr << "Não foi possível abrir 'data/paises.csv' para leitura. Criando novo arquivo." << std::endl;
    }

    // ------------ Carregar Modalidades ------------
    std::ifstream modalidadesFile("data/modalidades.csv");
    if (modalidadesFile.is_open()) {
        std::string line;
        while (std::getline(modalidadesFile, line)) {
            std::vector<std::string> parts = splitCSVLine(line);
            if (parts.size() == 3) { // codigo,nome,evento
                // ordem: nome,evento,codigo
                modalidades.push_back(new Modalidade(parts[1], parts[2], std::stoi(parts[0])));
            }
        }
        modalidadesFile.close();
    } else {
        std::cerr << "Não foi possível abrir 'data/modalidades.csv' para leitura. Criando novo arquivo." << std::endl;
    }

    // Estrutura temporária usada para armazenar dados de medalhas até resolver referência com Modalidade
    struct TempMedalhaData {
        Medalha* medalha;
        int modalidadeCodigo;
    };
    std::vector<TempMedalhaData> tempMedalhas;

    // ------------ Carregar Medalhas ------------
    std::ifstream medalhasFile("data/medalhas.csv");
    if (medalhasFile.is_open()) {
        std::string line;
        while (std::getline(medalhasFile, line)) {
            std::vector<std::string> parts = splitCSVLine(line);
            if (parts.size() == 4) { // id,tipo,modalidade_codigo,ano
                int id = std::stoi(parts[0]);
                std::string tipo = parts[1];
                int modalidadeCodigo = std::stoi(parts[2]);
                int ano = std::stoi(parts[3]);

                // Modalidade será atribuída depois
                Medalha* novaMedalha = new Medalha(id, tipo, nullptr, ano);
                todasMedalhas.push_back(novaMedalha);
                tempMedalhas.push_back({novaMedalha, modalidadeCodigo});
            }
        }
        medalhasFile.close();
    } else {
        std::cerr << "Não foi possível abrir 'data/medalhas.csv' para leitura. Criando novo arquivo." << std::endl;
    }

    // Estrutura temporária para resolver vínculos entre pessoas → país, modalidade, atleta, medalhas...
    struct TempPessoaData {
        Pessoa* pessoa;
        std::string paisCodigo;
        std::vector<int> modalidadeCodes; // Para atletas
        std::vector<int> medalhaIds;      // Para atletas
        std::vector<int> atletaIds;       // Para treinadores
    };
    std::vector<TempPessoaData> tempPessoas;

    // ------------ Carregar Pessoas (Atletas e Treinadores) ------------
    std::ifstream pessoasFile("data/pessoas.csv");
    if (pessoasFile.is_open()) {
        std::string line;
        while (std::getline(pessoasFile, line)) {
            std::vector<std::string> parts = splitCSVLine(line);

            // CSV mínimo: type,id,nome,genero,anoNasc,pais
            if (parts.size() >= 6) {
                std::string type = parts[0];
                int id = std::stoi(parts[1]);
                std::string nome = parts[2];
                std::string genero = parts[3];
                int anoNascimento = std::stoi(parts[4]);
                std::string paisCodigo = parts[5];

                Pessoa* novaPessoa = nullptr;
                TempPessoaData tempData;
                tempData.paisCodigo = paisCodigo;

                // ------- Caso seja Atleta -------
                if (type == "Atleta" && parts.size() >= 9) {
                    int participacoes = std::stoi(parts[6]);

                    // País é resolvido depois
                    novaPessoa = new Atleta(id, nome, genero, anoNascimento, nullptr, participacoes);

                    // Lê lista de modalidades (ex: "1;3;5")
                    std::istringstream modIss(parts[7]);
                    std::string code;
                    while (std::getline(modIss, code, ';')) {
                        if (!code.empty()) tempData.modalidadeCodes.push_back(std::stoi(code));
                    }

                    // Lê lista de medalhas (ex: "2;7;8")
                    std::istringstream medIss(parts[8]);
                    std::string medId;
                    while (std::getline(medIss, medId, ';')) {
                        if (!medId.empty()) tempData.medalhaIds.push_back(std::stoi(medId));
                    }

                }
                // ------- Caso seja Treinador -------
                else if (type == "Treinador" && parts.size() >= 7) {
                    novaPessoa = new Treinador(id, nome, genero, anoNascimento, nullptr);

                    std::istringstream atlIss(parts[6]);
                    std::string atlId;

                    // Lista com ids de atletas treinados
                    while (std::getline(atlIss, atlId, ';')) {
                        if (!atlId.empty()) tempData.atletaIds.push_back(std::stoi(atlId));
                    }
                }
                else {
                    // Caso haja erro no CSV
                    std::cerr << "Tipo de pessoa desconhecido ou dados incompletos: " << line << std::endl;
                    delete novaPessoa;
                    continue;
                }

                pessoas.push_back(novaPessoa);
                tempData.pessoa = novaPessoa;
                tempPessoas.push_back(tempData);
            }
        }
        pessoasFile.close();
    } else {
        std::cerr << "Não foi possível abrir 'data/pessoas.csv' para leitura. Criando novo arquivo." << std::endl;
    }

    // --------------------------------------------------------------------
    // Segunda passada de dados: agora que todos os objetos existem,
    // resolvemos as ligações entre eles.
    // --------------------------------------------------------------------

    // 1) Vincula cada medalha à sua modalidade correta
    for (const auto& tm : tempMedalhas) {
        tm.medalha->setModalidade(findModalidadeByCodigo(tm.modalidadeCodigo));
    }

    // 2) Resolve país, modalidades e medalhas de cada pessoa
    for (const auto& tp : tempPessoas) {
        tp.pessoa->setPais(findPaisByCodigo(tp.paisCodigo));

        // ---- Se for Atleta ----
        if (Atleta* atleta = dynamic_cast<Atleta*>(tp.pessoa)) {

            // Adiciona atleta ao país
            if (atleta->getPais()) {
                atleta->getPais()->addAtleta(atleta);
            }

            // Vincula modalidades
            for (int modCode : tp.modalidadeCodes) {
                if (Modalidade* mod = findModalidadeByCodigo(modCode)) {
                    atleta->addModalidade(mod);
                }
            }

            // Vincula medalhas
            for (int medId : tp.medalhaIds) {
                for (Medalha* m : todasMedalhas) {
                    if (m->getId() == medId) {
                        atleta->addMedalha(m);

                        // Adiciona medalha ao país se não estiver lá ainda
                        if (atleta->getPais()) {
                            bool medalExistsInCountry = false;

                            for (const auto& countryMedal : atleta->getPais()->getMedalhas()) {
                                if (countryMedal->getId() == m->getId()) {
                                    medalExistsInCountry = true;
                                    break;
                                }
                            }
                            if (!medalExistsInCountry) {
                                atleta->getPais()->addMedalha(m);
                            }
                        }
                        break;
                    }
                }
            }
        }

        // ---- Se for Treinador ----
        else if (Treinador* treinador = dynamic_cast<Treinador*>(tp.pessoa)) {

            // Atribui atletas ao treinador
            for (int atlId : tp.atletaIds) {
                for (Pessoa* p : pessoas) {
                    if (Atleta* coachedAtleta = dynamic_cast<Atleta*>(p)) {
                        if (coachedAtleta->getId() == atlId) {
                            treinador->addAtleta(coachedAtleta);
                            break;
                        }
                    }
                }
            }
        }
    }
} // Fim do carregarDados()


// Declarações antecipadas de funções de menu
void cadastrarPais();
void cadastrarAtleta();
void criarModalidade();
void criarMedalha();
void premiarAtletaComMedalha();
void exibirQuadroDeMedalhas();
void listarAtletasDeModalidade();
void associarAtletaModalidade();
void gerarRelatoriosEstatisticas();
void salvarDadosESair();

// Função segura para leitura de inteiros (evita travar ao digitar letras)
int getIntInput() {
    int value;
    while (!(std::cin >> value)) {
        std::cout << "Entrada inválida. Por favor, digite um número: ";
        std::cin.clear(); // limpa estado de erro
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // limpa lixo do buffer
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // consome resto da linha
    return value;
}

// Função simples para obter uma string do usuário
std::string getStringInput() {
    std::string value;
    std::getline(std::cin, value);
    return value;
}

// -------------------------------------------------------
// Função principal do sistema (menu)
// -------------------------------------------------------
int main() {
    carregarDados(); // Carrega os dados antes de iniciar o menu
    int escolha;

    do {
        std::cout << "\n======== SISTEMA DE GESTÃO DE EVENTOS OLÍMPICOS ========" << std::endl;
        std::cout << "1. Cadastrar país" << std::endl;
        std::cout << "2. Cadastrar atleta" << std::endl;
        std::cout << "3. Criar modalidade" << std::endl;
        std::cout << "4. Criar medalha" << std::endl;
        std::cout << "5. Premiar atleta com medalha" << std::endl;
        std::cout << "6. Exibir quadro de medalhas" << std::endl;
        std::cout << "7. Listar atletas de uma modalidade" << std::endl;
        std::cout << "8. Gerar relatórios e estatísticas" << std::endl;
        std::cout << "9. Associar atleta a modalidade" << std::endl;
        std::cout << "10. Salvar dados e sair" << std::endl;
        std::cout << "---------------------------------------------------------" << std::endl;
        std::cout << "Escolha uma opção: ";

        escolha = getIntInput(); // Entrada segura

        switch (escolha) {
            case 1: cadastrarPais(); break;
            case 2: cadastrarAtleta(); break;
            case 3: criarModalidade(); break;
            case 4: criarMedalha(); break;
            case 5: premiarAtletaComMedalha(); break;
            case 6: exibirQuadroDeMedalhas(); break;
            case 7: listarAtletasDeModalidade(); break;
            case 8: gerarRelatoriosEstatisticas(); break;
            case 9: associarAtletaModalidade(); break;
            case 10: salvarDadosESair(); break;
            default: std::cout << "Opção inválida. Tente novamente." << std::endl; break;
        }
    } while (escolha != 10);

    // Libera memória alocada manualmente
    for (Pais* p : paises) delete p;
    for (Modalidade* m : modalidades) delete m;
    for (Pessoa* p : pessoas) delete p; // Chama destrutores corretos (Atleta/Treinador)
    for (Medalha* m : todasMedalhas) delete m;

    return 0;
}

// -------------------------------------------------------
// Cadastro de país
// -------------------------------------------------------
void cadastrarPais() {
    std::cout << "\n--- Cadastrar País ---" << std::endl;
    std::cout << "Código do País: ";
    std::string codigo = getStringInput();
    std::cout << "Nome do País: ";
    std::string nome = getStringInput();

    // Verifica se o país já existe pelo código
    for (const auto& p : paises) {
        if (p->getCodigo() == codigo) {
            std::cout << "País com este código já existe." << std::endl;
            return;
        }
    }

    Pais* novoPais = new Pais(codigo, nome);
    paises.push_back(novoPais);
    std::cout << "País cadastrado com sucesso: " << *novoPais << std::endl;
}

void cadastrarAtleta() {
    std::cout << "\n--- Cadastrar Atleta ---" << std::endl; // Título da operação
    std::cout << "Nome do Atleta: ";
    std::string nome = getStringInput(); // Lê o nome digitado
    std::cout << "Gênero (M/F): ";
    std::string genero = getStringInput(); // Lê o gênero
    std::cout << "Ano de Nascimento: ";
    int anoNascimento = getIntInput(); // Lê ano de nascimento
    std::cout << "Número de Participações: ";
    int participacoes = getIntInput(); // Lê quantidade de participações

    // Seleciona o país do atleta
    if (paises.empty()) { // Se não houver países cadastrados, não tem como seguir
        std::cout << "Nenhum país cadastrado. Cadastre um país primeiro." << std::endl;
        return;
    }
    std::cout << "Países disponíveis:" << std::endl;
    for (size_t i = 0; i < paises.size(); ++i) { // Lista países numerados
        std::cout << i + 1 << ". " << *paises[i] << std::endl;
    }
    std::cout << "Escolha o número do país do atleta: ";
    int paisIndex = getIntInput(); // Número escolhido pelo usuário
    if (paisIndex < 1 || paisIndex > static_cast<int>(paises.size())) { // Valida opção
        std::cout << "Opção de país inválida." << std::endl;
        return;
    }
    Pais* paisSelecionado = paises[paisIndex - 1]; // Seleciona o país

    // Cria o atleta e o adiciona ao sistema
    Atleta* novoAtleta = new Atleta(nome, genero, anoNascimento, paisSelecionado, participacoes);
    pessoas.push_back(novoAtleta); // Guarda no vetor geral de pessoas
    paisSelecionado->addAtleta(novoAtleta); // Associa o atleta ao país
    std::cout << "Atleta cadastrado com sucesso: " << *novoAtleta << std::endl;
}

void criarModalidade() {
    std::cout << "\n--- Criar Modalidade ---" << std::endl; // Título
    std::cout << "Nome da Modalidade: ";
    std::string nome = getStringInput(); // Lê nome
    std::cout << "Evento (Ex: Olimpíadas de Verão, Olimpíadas de Inverno): ";
    std::string evento = getStringInput(); // Lê evento
    std::cout << "Código da Modalidade (número inteiro): ";
    int codigo = getIntInput(); // Lê código da modalidade

    // Valida se o código já existe
    for (const auto& m : modalidades) {
        if (m->getCodigo() == codigo) { // Se já existir, não cria outra
            std::cout << "Modalidade com este código já existe." << std::endl;
            return;
        }
    }

    // Cria e armazena a modalidade
    Modalidade* novaModalidade = new Modalidade(nome, evento, codigo);
    modalidades.push_back(novaModalidade);
    std::cout << "Modalidade criada com sucesso: " << *novaModalidade << std::endl;
}

void criarMedalha() {
    std::cout << "\n--- Criar Medalha ---" << std::endl;
    std::cout << "Tipo da Medalha (Ouro, Prata, Bronze): ";
    std::string tipo = getStringInput(); // Lê o tipo da medalha
    std::cout << "Ano da Conquista: ";
    int ano = getIntInput(); // Lê o ano

    // Validação: precisa haver modalidades para vincular a medalha
    if (modalidades.empty()) {
        std::cout << "Nenhuma modalidade cadastrada. Crie uma modalidade primeiro." << std::endl;
        return;
    }

    // Exibe lista de modalidades
    std::cout << "Modalidades disponíveis:" << std::endl;
    for (size_t i = 0; i < modalidades.size(); ++i) {
        std::cout << i + 1 << ". " << modalidades[i]->getNome() << " (" << modalidades[i]->getEvento() << ")" << std::endl;
    }

    std::cout << "Escolha o número da modalidade da medalha: ";
    int modalidadeIndex = getIntInput();

    // Valida modalidade escolhida
    if (modalidadeIndex < 1 || modalidadeIndex > static_cast<int>(modalidades.size())) {
        std::cout << "Opção de modalidade inválida." << std::endl;
        return;
    }

    Modalidade* modalidadeSelecionada = modalidades[modalidadeIndex - 1];

    // Cria a medalha, adiciona à lista global e mostra os dados
    Medalha* novaMedalha = new Medalha(tipo, modalidadeSelecionada, ano);
    todasMedalhas.push_back(novaMedalha);
    std::cout << "Medalha criada com sucesso: Tipo: " << novaMedalha->getTipo()
              << ", Ano: " << novaMedalha->getAno() << ", ID: " << novaMedalha->getId() << std::endl;
}

void premiarAtletaComMedalha() {
    std::cout << "\n--- Premiar Atleta com Medalha ---" << std::endl;

    // Validações iniciais
    if (pessoas.empty()) { // Não há atletas
        std::cout << "Nenhum atleta cadastrado." << std::endl;
        return;
    }
    if (modalidades.empty()) { // Não há modalidades, logo não há medalhas possíveis
        std::cout << "Nenhuma medalha disponível para premiação." << std::endl;
        return;
    }

    // Lista apenas atletas (pessoas pode ter treinadores)
    std::cout << "Atletas disponíveis:" << std::endl;
    std::vector<Atleta*> atletasDisponiveis;
    for (const auto& p : pessoas) {
        Atleta* atleta = dynamic_cast<Atleta*>(p); // Testa se é atleta
        if (atleta) {
            atletasDisponiveis.push_back(atleta);
            std::cout << atletasDisponiveis.size() << ". " << atleta->getNome()
                      << " (" << atleta->getPais()->getNome() << ")" << std::endl;
        }
    }

    if (atletasDisponiveis.empty()) {
        std::cout << "Nenhum atleta cadastrado para premiar." << std::endl;
        return;
    }

    std::cout << "Escolha o número do atleta a ser premiado: ";
    int atletaIndex = getIntInput(); // Escolhe atleta

    if (atletaIndex < 1 || atletaIndex > static_cast<int>(atletasDisponiveis.size())) {
        std::cout << "Opção de atleta inválida." << std::endl;
        return;
    }

    Atleta* atletaSelecionado = atletasDisponiveis[atletaIndex - 1];

    // Como ainda não existe seleção de medalha criada antes, cria uma na hora
    std::cout << "Criar nova medalha para premiar o atleta:" << std::endl;
    std::cout << "Tipo da Medalha (Ouro, Prata, Bronze): ";
    std::string tipo = getStringInput();
    std::cout << "Ano da Conquista: ";
    int ano = getIntInput();

    if (modalidades.empty()) { // Segurança extra
        std::cout << "Nenhuma modalidade cadastrada. Crie uma modalidade para a medalha." << std::endl;
        return;
    }

    // Lista modalidades
    std::cout << "Modalidades disponíveis:" << std::endl;
    for (size_t i = 0; i < modalidades.size(); ++i) {
        std::cout << i + 1 << ". " << modalidades[i]->getNome()
                  << " (" << modalidades[i]->getEvento() << ")" << std::endl;
    }
    std::cout << "Escolha o número da modalidade da medalha: ";
    int modalidadeIndex = getIntInput();

    if (modalidadeIndex < 1 || modalidadeIndex > static_cast<int>(modalidades.size())) {
        std::cout << "Opção de modalidade inválida." << std::endl;
        return;
    }

    Modalidade* modalidadeSelecionada = modalidades[modalidadeIndex - 1];

    // Cria medalha e registra globalmente
    Medalha* novaMedalha = new Medalha(tipo, modalidadeSelecionada, ano);
    todasMedalhas.push_back(novaMedalha);

    // Associa a medalha ao atleta
    atletaSelecionado->addMedalha(novaMedalha);

    // Garante que o atleta esteja associado à modalidade da medalha
    atletaSelecionado->addModalidade(modalidadeSelecionada);

    // Registra medalha no país do atleta
    if (atletaSelecionado->getPais()) {
        atletaSelecionado->getPais()->addMedalha(novaMedalha);
    }

    std::cout << "Atleta " << atletaSelecionado->getNome()
              << " premiado com medalha de " << novaMedalha->getTipo()
              << " em " << modalidadeSelecionada->getNome() << "." << std::endl;
}

void associarAtletaModalidade() {
    std::cout << "\n--- Associar Atleta a Modalidade ---" << std::endl;

    // Validações iniciais
    if (pessoas.empty()) {
        std::cout << "Nenhum atleta cadastrado." << std::endl;
        return;
    }
    if (modalidades.empty()) {
        std::cout << "Nenhuma modalidade cadastrada." << std::endl;
        return;
    }

    // Lista somente atletas
    std::cout << "Atletas disponíveis:" << std::endl;
    std::vector<Atleta*> atletasDisponiveis;
    for (const auto& p : pessoas) {
        if (Atleta* atleta = dynamic_cast<Atleta*>(p)) {
            atletasDisponiveis.push_back(atleta);
            std::cout << atletasDisponiveis.size() << ". " << atleta->getNome()
                      << " (" << atleta->getPais()->getNome() << ")" << std::endl;
        }
    }

    if (atletasDisponiveis.empty()) {
        std::cout << "Nenhum atleta cadastrado." << std::endl;
        return;
    }

    std::cout << "Escolha o número do atleta: ";
    int atletaIndex = getIntInput(); // Seleciona atleta

    if (atletaIndex < 1 || atletaIndex > static_cast<int>(atletasDisponiveis.size())) {
        std::cout << "Opção de atleta inválida." << std::endl;
        return;
    }

    Atleta* atletaSelecionado = atletasDisponiveis[atletaIndex - 1];

    // Lista modalidades
    std::cout << "Modalidades disponíveis:" << std::endl;
    for (size_t i = 0; i < modalidades.size(); ++i) {
        std::cout << i + 1 << ". " << modalidades[i]->getNome()
                  << " (" << modalidades[i]->getEvento() << ")" << std::endl;
    }

    std::cout << "Escolha o número da modalidade: ";
    int modalidadeIndex = getIntInput();

    if (modalidadeIndex < 1 || modalidadeIndex > static_cast<int>(modalidades.size())) {
        std::cout << "Opção de modalidade inválida." << std::endl;
        return;
    }

    Modalidade* modalidadeSelecionada = modalidades[modalidadeIndex - 1];

    // Associa atleta à modalidade escolhida
    atletaSelecionado->addModalidade(modalidadeSelecionada);

    std::cout << "Atleta " << atletaSelecionado->getNome()
              << " associado à modalidade " << modalidadeSelecionada->getNome()
              << " com sucesso." << std::endl;
}

void exibirQuadroDeMedalhas() {
    std::cout << "\n--- Exibir Quadro de Medalhas ---" << std::endl;
    std::cout << "Ano do Evento: ";
    int ano = getIntInput(); // Ano para filtrar
    std::cout << "Nome do Evento (Ex: Olimpíadas de Verão): ";
    std::string evento = getStringInput(); // Evento para filtrar

    // Aqui apenas delega a exibição para cada país
    std::cout << "\nQuadro de Medalhas para o ano " << ano
              << " e evento " << evento << ":" << std::endl;

    for (const auto& p : paises) {
        p->exibirQuadroMedalhas(ano, evento); // Ainda não implementado
    }
}

void listarAtletasDeModalidade() {
    std::cout << "\n--- Listar Atletas de uma Modalidade ---" << std::endl;

    // Verifica se há modalidades cadastradas
    if (modalidades.empty()) {
        std::cout << "Nenhuma modalidade cadastrada." << std::endl;
        return;
    }

    // Lista modalidades disponíveis
    std::cout << "Modalidades disponíveis:" << std::endl;
    for (size_t i = 0; i < modalidades.size(); ++i) {
        std::cout << i + 1 << ". " << modalidades[i]->getNome()
                  << " (" << modalidades[i]->getEvento() << ")" << std::endl;
    }

    std::cout << "Escolha o número da modalidade para listar atletas: ";
    int modalidadeIndex = getIntInput();

    // Validação da escolha
    if (modalidadeIndex < 1 || modalidadeIndex > static_cast<int>(modalidades.size())) {
        std::cout << "Opção de modalidade inválida." << std::endl;
        return;
    }

    Modalidade* modalidadeSelecionada = modalidades[modalidadeIndex - 1];

    std::cout << "\nAtletas na modalidade " << modalidadeSelecionada->getNome() << ":" << std::endl;
    
    bool foundAtletas = false; // Flag para saber se algum atleta pertence à modalidade

    // Procura entre todas as pessoas cadastradas
    for (const auto& p : pessoas) {
        Atleta* atleta = dynamic_cast<Atleta*>(p); // Somente atletas
        if (atleta) {
            const auto& atletaModalidades = atleta->getModalidades(); // Modalidades do atleta
            for (const auto& am : atletaModalidades) {
                if (am->getCodigo() == modalidadeSelecionada->getCodigo()) { // Match encontrado
                    atleta->exibirDados();
                    foundAtletas = true;
                    break;
                }
            }
        }
    }

    if (!foundAtletas) {
        std::cout << "Nenhum atleta encontrado nesta modalidade." << std::endl;
    }
}

void gerarRelatoriosEstatisticas() {
    std::cout << "\n--- Gerar Relatórios e Estatísticas ---" << std::endl;
    std::cout << "Esta funcionalidade será implementada em breve." << std::endl; // Placeholder
}

void salvarDados() {
    std::cout << "Salvando dados..." << std::endl;

    // Salva países no CSV
    std::ofstream paisesFile("data/paises.csv");
    if (paisesFile.is_open()) {
        for (const auto& pais : paises) {
            paisesFile << pais->toCSVString() << std::endl; // Converte p/ CSV
        }
        paisesFile.close();
    } else {
        std::cerr << "Não foi possível abrir 'data/paises.csv' para escrita." << std::endl;
    }

    // Salva modalidades
    std::ofstream modalidadesFile("data/modalidades.csv");
    if (modalidadesFile.is_open()) {
        for (const auto& modalidade : modalidades) {
            modalidadesFile << modalidade->toCSVString() << std::endl;
        }
        modalidadesFile.close();
    } else {
        std::cerr << "Não foi possível abrir 'data/modalidades.csv' para escrita." << std::endl;
    }

    // Salva pessoas (atletas e treinadores)
    std::ofstream pessoasFile("data/pessoas.csv");
    if (pessoasFile.is_open()) {
        for (const auto& pessoa : pessoas) {

            // Identifica o tipo usando RTTI
            if (Atleta* atleta = dynamic_cast<Atleta*>(pessoa)) {
                pessoasFile << "Atleta," << atleta->toCSVString() << std::endl;
            } 
            else if (Treinador* treinador = dynamic_cast<Treinador*>(pessoa)) {
                pessoasFile << "Treinador," << treinador->toCSVString() << std::endl;
            } 
            else { // Fallback — não deveria acontecer
                pessoasFile << "Pessoa," << pessoa->toCSVString() << std::endl;
            }
        }
        pessoasFile.close();
    } else {
        std::cerr << "Não foi possível abrir 'data/pessoas.csv' para escrita." << std::endl;
    }

    // Salva medalhas
    std::ofstream medalhasFile("data/medalhas.csv");
    if (medalhasFile.is_open()) {
        for (const auto& medalha : todasMedalhas) {
            medalhasFile << medalha->toCSVString() << std::endl;
        }
        medalhasFile.close();
    } else {
        std::cerr << "Não foi possível abrir 'data/medalhas.csv' para escrita." << std::endl;
    }

    std::cout << "Dados salvos com sucesso." << std::endl; // Confirmação final
}

void salvarDadosESair() {
    salvarDados(); // Salva tudo antes de encerrar
    std::cout << "Saindo do sistema." << std::endl; // Mensagem final
}