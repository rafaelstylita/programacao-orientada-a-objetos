#pragma once
#include <string>
#include <iostream> // Necessário para permitir o uso de std::ostream no operador <<

// Classe que representa uma modalidade esportiva (ex: Atletismo, Natação etc.)
class Modalidade{
private:
    std::string nome;   // Nome da modalidade
    std::string evento; // Evento onde ela ocorre (ex: Olimpíadas de Verão)
    int codigo;         // Código numérico único para identificar a modalidade

public:
    // Construtor inicializa todos os atributos da modalidade
    Modalidade(std::string nome, std::string evento, int codigo);
    ~Modalidade(){} // Destrutor simples, nada precisa ser liberado

    // Retorna o nome da modalidade
    std::string getNome() const;
    // Atualiza o nome da modalidade
    void setNome(const std::string& nome);

    // Retorna o evento (ex: Verão / Inverno)
    std::string getEvento() const;
    // Define o evento ao qual a modalidade pertence
    void setEvento(const std::string& evento);

    // Retorna o código identificador da modalidade
    int getCodigo() const;
    // Permite alterar o código, caso necessário
    void setCodigo(int codigo);

    // Exibe os dados da modalidade usando o operador <<
    void exibirDados() const;

    // Converte os dados da modalidade para uma linha CSV
    std::string toCSVString() const;

    // Permite imprimir Modalidade diretamente com cout << objeto
    friend std::ostream& operator<<(std::ostream& out, const Modalidade& obj);
};
