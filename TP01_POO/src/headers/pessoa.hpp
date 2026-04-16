#pragma once
#include <string>
#include <iostream>
#include "pais.hpp" // Necessário para usar ponteiros de Pais dentro da classe

// Classe base Pessoa — serve como fundamento para Atleta e Treinador
class Pessoa {
protected: // Permite que classes derivadas acessem estes atributos
    static int nextId; // Contador estático usado para gerar IDs únicos automaticamente
    int id; // Identificador da pessoa
    std::string nome; // Nome da pessoa
    std::string genero; // Gênero (M/F ou outro)
    int anoNascimento; // Ano de nascimento
    Pais* pais; // Associação com um país (ponteiro, não é dono do objeto)

public:
    // Construtor comum para criar novas pessoas normalmente
    Pessoa(std::string nome, std::string genero, int anoNascimento, Pais* pais);

    // Construtor alternativo usado quando os dados vêm de um arquivo CSV
    // (permite definir manualmente o ID)
    Pessoa(int id, std::string nome, std::string genero, int anoNascimento, Pais* pais);

    // Destrutor virtual — garante que o destrutor correto seja chamado
    // quando trabalhamos com polimorfismo
    virtual ~Pessoa();

    // Métodos de acesso para o ID
    int getId() const;
    void setId(int id); // Usado principalmente ao carregar dados de CSV

    // Getters e setters do nome
    std::string getNome() const;
    void setNome(const std::string& nome);

    // Getters e setters para gênero
    std::string getGenero() const;
    void setGenero(const std::string& genero);

    // Ano de nascimento
    int getAnoNascimento() const;
    void setAnoNascimento(int anoNascimento);

    // País associado
    Pais* getPais() const;
    void setPais(Pais* pais);

    // Exibe os dados principais da pessoa — pode ser sobrescrito por classes filhas
    virtual void exibirDados() const;

    // Gera uma linha CSV representando a pessoa — pode ser sobrescrito pelas subclasses
    virtual std::string toCSVString() const;

    // Permite usar operador << para imprimir Pessoa diretamente
    friend std::ostream& operator<<(std::ostream& out, const Pessoa& obj);
};
