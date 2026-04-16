#pragma once
#include <string>
#include <vector>
#include "pessoa.hpp"
#include "atleta.hpp" // Necessário para usar ponteiros de Atleta dentro da classe

// A classe Treinador herda de Pessoa e representa um técnico responsável por atletas
class Treinador : public Pessoa {
private:
    std::vector<Atleta*> atletas; // Lista de atletas treinados por este treinador

public:
    // Construtor padrão para criar treinador novo
    Treinador(std::string nome, std::string genero, int anoNascimento, Pais* pais);

    // Construtor usado quando os dados vêm de arquivo (permite definir o ID)
    Treinador(int id, std::string nome, std::string genero, int anoNascimento, Pais* pais);

    // Destrutor — a classe não é dona dos atletas, então só limpa o vetor
    ~Treinador();

    // Adiciona um atleta a este treinador
    void addAtleta(Atleta* atleta);

    // Retorna a lista de atletas associados ao treinador
    const std::vector<Atleta*>& getAtletas() const;

    // Exibe os dados do treinador, complementando a impressão da classe base
    void exibirDados() const override;

    // Converte o objeto para uma linha CSV (útil para salvar em arquivo)
    std::string toCSVString() const override;

    // Permite imprimir um Treinador usando operador <<
    friend std::ostream& operator<<(std::ostream& out, const Treinador& obj);
};
