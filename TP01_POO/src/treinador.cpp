#include "headers/treinador.hpp"
#include <iostream>

// Construtor que repassa os dados para o construtor da classe Pessoa
Treinador::Treinador(std::string nome, std::string genero, int anoNascimento, Pais* pais)
    : Pessoa(nome, genero, anoNascimento, pais) {}

// Construtor alternativo que também inclui um ID antes de repassar à classe base Pessoa
Treinador::Treinador(int id, std::string nome, std::string genero, int anoNascimento, Pais* pais)
    : Pessoa(id, nome, genero, anoNascimento, pais) {}

// Destrutor do treinador
Treinador::~Treinador() {
    // Limpa o vetor de atletas (só remove os ponteiros, não deleta os objetos)
    atletas.clear();
}

// Adiciona um atleta à lista interna do treinador
void Treinador::addAtleta(Atleta* atleta) {
    atletas.push_back(atleta);
}

// Retorna a lista de atletas treinados (como referência constante)
const std::vector<Atleta*>& Treinador::getAtletas() const {
    return atletas;
}

// Exibe na tela os dados herdados da classe Pessoa + os atletas treinados
void Treinador::exibirDados() const {
    Pessoa::exibirDados(); // Chama o método de exibição da classe base
    std::cout << "Atletas treinados: ";
    if (atletas.empty()) {
        std::cout << "Nenhum" << std::endl; // Caso não haja atletas associados
    } else {
        // Percorre os atletas e mostra o nome de cada um
        for (const auto& atl : atletas) {
            std::cout << atl->getNome() << " ";
        }
        std::cout << std::endl;
    }
}

// Sobrecarga do operador << para permitir impressão direta do objeto Treinador
std::ostream& operator<<(std::ostream& out, const Treinador& obj) {
    out << static_cast<const Pessoa&>(obj); // Faz cast para Pessoa e usa seu operador<<
    out << ", Atletas treinados: " << obj.atletas.size(); // Mostra apenas a quantidade
    return out;
}

// Gera uma string CSV com dados da Pessoa + IDs dos atletas treinados
std::string Treinador::toCSVString() const {
    std::string csv = Pessoa::toCSVString(); // Começa com os dados da classe base

    std::string atleta_ids;
    // Concatena todos os IDs dos atletas separados por ponto e vírgula
    for (const auto& atl : atletas) {
        atleta_ids += std::to_string(atl->getId()) + ";";
    }
    // Remove o último ';' se existir
    if (!atleta_ids.empty()) {
        atleta_ids.pop_back();
    }
    csv += "," + atleta_ids; // Adiciona a lista ao CSV final

    return csv;
}
