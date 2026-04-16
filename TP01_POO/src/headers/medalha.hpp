#pragma once
#include <string>
#include <iostream> // Necessário para usar std::ostream na sobrecarga de operador
#include "modalidade.hpp" // Inclui a classe Modalidade, já que Medalha referencia ela

class Medalha{
private:
    static int nextId; // Controla geração automática de IDs únicos para as medalhas
    int id;            // Identificador único da medalha
    std::string tipo;  // Tipo da medalha (ex: ouro, prata, bronze)
    Modalidade* modalidade; // Ponteiro para a modalidade na qual a medalha foi conquistada
    int ano;           // Ano em que a medalha foi obtida

public:
    // Construtor comum — usado para criar novas medalhas normalmente, gerando ID automático
    Medalha(std::string tipo, Modalidade* modalidade, int ano);

    // Construtor usado ao carregar dados de CSV — permite definir um ID já existente
    Medalha(int id, std::string tipo, Modalidade* modalidade, int ano);

    ~Medalha(){} // Destrutor simples, nada especial para liberar aqui

    int getId() const;       // Retorna o ID da medalha
    void setId(int id);      // Permite alterar o ID (costuma ser usado ao carregar CSV)

    std::string getTipo() const;      // Retorna o tipo (ouro, prata, bronze)
    void setTipo(const std::string& tipo); // Altera o tipo de medalha

    Modalidade* getModalidade() const;     // Retorna a modalidade associada
    void setModalidade(Modalidade* modalidade); // Define/atualiza a modalidade

    int getAno() const;        // Retorna o ano da medalha
    void setAno(int ano);      // Atualiza o ano

    void exibirDados() const;  // Exibe as informações da medalha na tela

    std::string toCSVString() const; // Retorna uma string formatada para salvar em CSV

    // Permite imprimir o objeto diretamente com `std::cout << medalha`
    friend std::ostream& operator<<(std::ostream& out, const Medalha& obj);
};
