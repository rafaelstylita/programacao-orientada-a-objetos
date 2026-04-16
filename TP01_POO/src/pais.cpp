#include "headers/pais.hpp"
#include "headers/atleta.hpp" // Incluído porque a classe usa ponteiros para Atleta
#include "headers/medalha.hpp" // Incluído porque também usa ponteiros para Medalha
#include <iostream>

// Construtor simples que inicializa código e nome do país
Pais::Pais(std::string codigo, std::string nome) : codigo(codigo), nome(nome) {}

Pais::~Pais() {
    // Destrutor do país
    // Aqui apenas limpamos os vetores, pois o país não é responsável por destruir atletas/medalhas
    atletas.clear();
    medalhas.clear();
}

// Retorna o código do país (ex: BRA, USA...)
std::string Pais::getCodigo() const {
    return codigo;
}

// Retorna o nome do país
std::string Pais::getNome() const {
    return nome;
}

// Atualiza o nome do país
void Pais::setNome(const std::string& nome) {
    this->nome = nome;
}

// Adiciona um atleta à lista interna
void Pais::addAtleta(Atleta* atleta) {
    atletas.push_back(atleta);
}

// Retorna todos os atletas associados ao país
const std::vector<Atleta*>& Pais::getAtletas() const {
    return atletas;
}

// Adiciona uma medalha à lista do país
void Pais::addMedalha(Medalha* medalha) {
    medalhas.push_back(medalha);
}

// Retorna todas as medalhas do país
const std::vector<Medalha*>& Pais::getMedalhas() const {
    return medalhas;
}

// Método provisório para calcular classificação de um país em um evento
int Pais::getClassificacao(int ano, const std::string& evento) const {
    // Neste momento, apenas imprime e retorna 0
    std::cout << "Calculating classification for " << nome << " in " << evento << " " << ano << std::endl;
    return 0;
}

// Exibe o quadro de medalhas do país para determinado evento/ano
void Pais::exibirQuadroMedalhas(int ano, const std::string& evento) const {
    // Apenas imprime por enquanto (implementação futura)
    std::cout << "Displaying medal table for " << nome << " in " << evento << " " << ano << std::endl;
}

// Permite imprimir um objeto Pais usando <<
std::ostream& operator<<(std::ostream& out, const Pais& obj) {
    out << "País: " << obj.nome << " (Código: " << obj.codigo << ")";
    return out;
}

// Retorna o conteúdo do país no formato CSV
std::string Pais::toCSVString() const {
    return codigo + "," + nome;
}
