#include "headers/pessoa.hpp"

// Inicialização do membro estático que controla o próximo ID disponível
int Pessoa::nextId = 1;

// Construtor padrão que gera automaticamente um ID sequencial
Pessoa::Pessoa(std::string nome, std::string genero, int anoNascimento, Pais* pais)
    : id(Pessoa::nextId++), nome(nome), genero(genero), anoNascimento(anoNascimento), pais(pais) {}

// Construtor alternativo que recebe um ID manualmente
Pessoa::Pessoa(int id, std::string nome, std::string genero, int anoNascimento, Pais* pais)
    : id(id), nome(nome), genero(genero), anoNascimento(anoNascimento), pais(pais) {
    // Ajusta o nextId caso o ID informado seja maior que o atual
    if (id >= Pessoa::nextId) {
        Pessoa::nextId = id + 1;
    }
}

Pessoa::~Pessoa() {
    // Destrutor vazio, pois não há recursos específicos para liberar
}

// Retorna o ID da pessoa
int Pessoa::getId() const {
    return id;
}

// Define um novo ID manualmente
void Pessoa::setId(int id) {
    this->id = id;
}

// Retorna o nome da pessoa
std::string Pessoa::getNome() const {
    return nome;
}

// Atualiza o nome
void Pessoa::setNome(const std::string& nome) {
    this->nome = nome;
}

// Retorna o gênero
std::string Pessoa::getGenero() const {
    return genero;
}

// Atualiza o gênero
void Pessoa::setGenero(const std::string& genero) {
    this->genero = genero;
}

// Retorna o ano de nascimento
int Pessoa::getAnoNascimento() const {
    return anoNascimento;
}

// Atualiza o ano de nascimento
void Pessoa::setAnoNascimento(int anoNascimento) {
    this->anoNascimento = anoNascimento;
}

// Retorna o país associado
Pais* Pessoa::getPais() const {
    return pais;
}

// Define um novo país
void Pessoa::setPais(Pais* pais) {
    this->pais = pais;
}

// Exibe os dados da pessoa no console
void Pessoa::exibirDados() const {
    std::cout << "Nome: " << nome << std::endl;
    std::cout << "Gênero: " << genero << std::endl;
    std::cout << "Ano de Nascimento: " << anoNascimento << std::endl;
    if (pais) {
        std::cout << "País: " << pais->getNome() << std::endl; // Caso exista um país
    } else {
        std::cout << "País: N/A" << std::endl; // Caso não tenha país associado
    }
}

// Permite imprimir uma Pessoa diretamente com <<
std::ostream& operator<<(std::ostream& out, const Pessoa& obj) {
    out << "Nome: " << obj.nome << ", Gênero: " << obj.genero << ", Ano Nasc: " << obj.anoNascimento;
    if (obj.pais) {
        out << ", País: " << obj.pais->getNome(); // Inclui o nome do país se existir
    }
    return out;
}

// Gera uma linha CSV contendo os dados da pessoa
std::string Pessoa::toCSVString() const {
    std::string csv = std::to_string(id) + "," + nome + "," + genero + "," + std::to_string(anoNascimento);
    if (pais) {
        csv += "," + pais->getCodigo(); // Adiciona código do país
    } else {
        csv += ","; // Campo vazio caso não tenha país
    }
    return csv;
}
