#pragma once
#include <string>
#include <vector> // Necessário para armazenar listas de atletas e medalhas
#include <iostream> // Necessário para o operador de saída (<<)

// Declarações antecipadas para evitar dependência circular entre headers
class Atleta;
class Medalha;

class Pais{
private:
    std::string codigo; // Código do país (ex: BRA, USA, etc.)
    std::string nome;   // Nome completo do país
    std::vector<Atleta*> atletas; // Lista de atletas associados ao país
    std::vector<Medalha*> medalhas; // Medalhas conquistadas pelo país

public:
    // Construtor simples, recebe código e nome do país
    Pais(std::string codigo, std::string nome);

    // Destrutor — não apaga atletas/medalhas, pois não é dono dos ponteiros
    ~Pais();

    // Getters básicos do país
    std::string getCodigo() const;
    std::string getNome() const;

    // Permite alterar o nome do país se necessário
    void setNome(const std::string& nome);

    // Associa um atleta ao país
    void addAtleta(Atleta* atleta);
    const std::vector<Atleta*>& getAtletas() const; // Retorna vetor de atletas

    // Registra uma medalha conquistada pelo país
    void addMedalha(Medalha* medalha);
    const std::vector<Medalha*>& getMedalhas() const; // Retorna vetor de medalhas

    // Calcula posição do país no quadro de medalhas (implementação depende da lógica)
    int getClassificacao(int ano, const std::string& evento) const;

    // Exibe no console o quadro de medalhas filtrado por ano e evento
    void exibirQuadroMedalhas(int ano, const std::string& evento) const;

    // Retorna os dados do país formatados em CSV
    std::string toCSVString() const;

    // Permite imprimir um país diretamente usando cout << pais
    friend std::ostream& operator<<(std::ostream& out, const Pais& obj);
};
