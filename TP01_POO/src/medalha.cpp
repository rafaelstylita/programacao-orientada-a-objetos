#include "headers/medalha.hpp"
#include <iostream>

// Inicializa o atributo estático usado para gerar IDs automáticos
int Medalha::nextId = 1;

// Construtor que cria uma medalha com ID gerado automaticamente
Medalha::Medalha(std::string tipo, Modalidade* modalidade, int ano){
    this->id = Medalha::nextId++;   // ID sequencial
    this->tipo = tipo;
    this->modalidade = modalidade;
    this->ano = ano;
}

// Construtor usado quando o ID já existe (por exemplo, leitura de arquivo)
Medalha::Medalha(int id, std::string tipo, Modalidade* modalidade, int ano){
    this->id = id;
    this->tipo = tipo;
    this->modalidade = modalidade;
    this->ano = ano;

    // Ajusta o nextId caso o ID lido seja maior que o atual
    if (id >= Medalha::nextId) {
        Medalha::nextId = id + 1;
    }
}

// Retorna o ID da medalha
int Medalha::getId() const {
    return id;
}

// Atualiza o ID manualmente (raro de usar, mas existe)
void Medalha::setId(int id) {
    this->id = id;
}

// Retorna o tipo da medalha (Ouro, Prata, Bronze)
std::string Medalha::getTipo() const {
    return tipo;
}

// Modifica o tipo da medalha
void Medalha::setTipo(const std::string& tipo) {
    this->tipo = tipo;
}

// Retorna a modalidade associada à medalha
Modalidade* Medalha::getModalidade() const {
    return modalidade;
}

// Define uma nova modalidade para a medalha
void Medalha::setModalidade(Modalidade* modalidade) {
    this->modalidade = modalidade;
}

// Retorna o ano em que a medalha foi conquistada
int Medalha::getAno() const {
    return ano;
}

// Atualiza o ano da medalha
void Medalha::setAno(int ano) {
    this->ano = ano;
}

// Exibe os dados chamando o operador <<
void Medalha::exibirDados() const {
    std::cout << *this;
}

// Sobrecarga do operador << para imprimir a medalha de forma amigável
std::ostream& operator<<(std::ostream& out, const Medalha& obj){
    out << "Tipo: " << obj.tipo  << "\n"
        << "Modalidade: " << *obj.modalidade  // Imprime a modalidade inteira
        << "Ano: " << obj.ano << std::endl;
    return out;
}

// Gera uma string CSV com ID, tipo, código da modalidade e ano
std::string Medalha::toCSVString() const {
    std::string csv = std::to_string(id) + "," + tipo;

    if (modalidade) {
        csv += "," + std::to_string(modalidade->getCodigo());  // Código da modalidade
    } else {
        csv += ","; // Campo vazio caso não haja modalidade associada
    }

    csv += "," + std::to_string(ano);
    return csv;
}
