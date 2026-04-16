#include "headers/modalidade.hpp"
#include <iostream>

// Construtor que inicializa os atributos da modalidade
Modalidade::Modalidade(std::string nome, std::string evento, int codigo){
    this->nome = nome;
    this->evento = evento;
    this->codigo = codigo;
}

// Retorna o nome da modalidade
std::string Modalidade::getNome() const {
    return nome;
}

// Atualiza o nome da modalidade
void Modalidade::setNome(const std::string& nome) {
    this->nome = nome;
}

// Retorna o nome do evento (ex: "Olimpíadas", "Mundial", etc.)
std::string Modalidade::getEvento() const {
    return evento;
}

// Atualiza o evento
void Modalidade::setEvento(const std::string& evento) {
    this->evento = evento;
}

// Retorna o código único da modalidade
int Modalidade::getCodigo() const {
    return codigo;
}

// Atualiza o código da modalidade
void Modalidade::setCodigo(int codigo) {
    this->codigo = codigo;
}

// Exibe os dados chamando o operador <<
void Modalidade::exibirDados() const {
    std::cout << *this;
}

// Sobrecarga do operador << para permitir impressão direta da modalidade
std::ostream& operator<<(std::ostream& out, const Modalidade& obj){
    out << "Nome: " << obj.nome
        << "\nCodigo: " << obj.codigo
        << "\nEvento: " << obj.evento << std::endl; // Exibe todos os dados da modalidade
    return out;
}

// Retorna os dados em formato CSV para gravação em arquivo
std::string Modalidade::toCSVString() const {
    return std::to_string(codigo) + "," + nome + "," + evento;
}
