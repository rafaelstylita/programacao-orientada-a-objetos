#include "headers/atleta.hpp"
#include <iostream>

// Construtor que cria um atleta novo, chamando o construtor da classe Pessoa
Atleta::Atleta(std::string nome, std::string genero, int anoNascimento, Pais* pais, int participacoes)
    : Pessoa(nome, genero, anoNascimento, pais), participacoes(participacoes) {}


// Construtor usado quando o ID já existe (vindo de arquivo, por exemplo)
Atleta::Atleta(int id, std::string nome, std::string genero, int anoNascimento, Pais* pais, int participacoes)
    : Pessoa(id, nome, genero, anoNascimento, pais), participacoes(participacoes) {}


// Destrutor — limpa os vetores, mas não deleta os objetos (apenas remove os ponteiros)
Atleta::~Atleta() {
    modalidades.clear(); // esvazia a lista de modalidades do atleta
    medalhas.clear();    // esvazia a lista de medalhas do atleta
}


// Retorna o número de participações do atleta
int Atleta::getParticipacoes() const {
    return participacoes;
}


// Atualiza o número de participações
void Atleta::setParticipacoes(int participacoes) {
    this->participacoes = participacoes;
}


// Adiciona uma modalidade ao atleta, evitando duplicatas
void Atleta::addModalidade(Modalidade* modalidade) {
    for (const auto& mod : modalidades) {            // percorre as modalidades já registradas
        if (mod->getCodigo() == modalidade->getCodigo()) {
            return; // se já tiver essa modalidade, sai sem adicionar
        }
    }
    modalidades.push_back(modalidade); // adiciona caso não exista ainda
}


// Retorna todas as modalidades associadas ao atleta
const std::vector<Modalidade*>& Atleta::getModalidades() const {
    return modalidades;
}


// Adiciona uma medalha (não evita duplicata)
void Atleta::addMedalha(Medalha* medalha) {
    medalhas.push_back(medalha);
}


// Retorna todas as medalhas do atleta
const std::vector<Medalha*>& Atleta::getMedalhas() const {
    return medalhas;
}


// Exibe todos os dados do atleta no console
void Atleta::exibirDados() const {
    Pessoa::exibirDados(); // mostra dados básicos (nome, país etc.)
    
    std::cout << "Participações: " << participacoes << std::endl;

    // Lista as modalidades
    std::cout << "Modalidades: ";
    if (modalidades.empty()) {
        std::cout << "Nenhuma" << std::endl;
    } else {
        for (const auto& mod : modalidades) {
            std::cout << mod->getNome() << " "; // só imprime o nome da modalidade
        }
        std::cout << std::endl;
    }

    // Lista as medalhas
    std::cout << "Medalhas: ";
    if (medalhas.empty()) {
        std::cout << "Nenhuma" << std::endl;
    } else {
        for (const auto& med : medalhas) {
            // imprime tipo + ano da medalha
            std::cout << med->getTipo() << " (" << med->getAno() << ") ";
        }
        std::cout << std::endl;
    }
}


// Sobrecarga do operador << para imprimir o objeto mais facilmente
std::ostream& operator<<(std::ostream& out, const Atleta& obj) {
    out << static_cast<const Pessoa&>(obj);   // imprime os dados da classe base
    out << ", Participações: " << obj.participacoes;
    return out;
}


// Gera uma string CSV com os dados do atleta
std::string Atleta::toCSVString() const {
    std::string csv = Pessoa::toCSVString(); // começa pelos dados da Pessoa
    csv += "," + std::to_string(participacoes);

    // Adiciona os códigos das modalidades separados por ";"
    std::string modalidade_codes;
    for (const auto& mod : modalidades) {
        modalidade_codes += std::to_string(mod->getCodigo()) + ";";
    }
    if (!modalidade_codes.empty()) {
        modalidade_codes.pop_back(); // remove o último ";"
    }
    csv += "," + modalidade_codes;

    // Adiciona os IDs das medalhas separados por ";"
    std::string medalha_ids;
    for (const auto& med : medalhas) {
        medalha_ids += std::to_string(med->getId()) + ";";
    }
    if (!medalha_ids.empty()) {
        medalha_ids.pop_back(); // remove o último ";"
    }
    csv += "," + medalha_ids;

    return csv;
}
