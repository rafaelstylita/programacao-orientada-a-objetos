#pragma once
#include <string>
#include <vector>
#include "pessoa.hpp"
#include "modalidade.hpp"
#include "medalha.hpp"

class Atleta : public Pessoa {
private:
    int participacoes;                       // Quantidade de participações em eventos/olimpíadas
    std::vector<Modalidade*> modalidades;    // Lista de modalidades nas quais o atleta compete
    std::vector<Medalha*> medalhas;          // Medalhas conquistadas pelo atleta

public:
    // Construtor comum utilizado para criar novos atletas
    Atleta(std::string nome, std::string genero, int anoNascimento, Pais* pais, int participacoes);

    // Construtor usado ao carregar dados de arquivo CSV (permite definir um ID já existente)
    Atleta(int id, std::string nome, std::string genero, int anoNascimento, Pais* pais, int participacoes);

    ~Atleta(); // Destrutor — vai limpar os vetores, mas não deleta objetos externos

    int getParticipacoes() const;            // Retorna o número de participações
    void setParticipacoes(int participacoes); // Atualiza o número de participações

    // Adiciona uma modalidade ao atleta (evitando duplicatas)
    void addModalidade(Modalidade* modalidade);

    // Retorna o vetor completo de modalidades
    const std::vector<Modalidade*>& getModalidades() const;

    // Adiciona uma medalha ao atleta
    void addMedalha(Medalha* medalha);

    // Retorna o vetor completo de medalhas
    const std::vector<Medalha*>& getMedalhas() const;

    // Exibe todos os dados do atleta (sobrescrita de Pessoa::exibirDados)
    void exibirDados() const override;

    // Retorna uma string formatada para salvar o atleta em CSV
    std::string toCSVString() const override;

    // Permite imprimir o objeto diretamente com "std::cout << atleta"
    friend std::ostream& operator<<(std::ostream& out, const Atleta& obj);
};
