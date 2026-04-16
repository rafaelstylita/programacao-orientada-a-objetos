#include "../src/headers/atleta.hpp"
#include "../src/headers/pais.hpp"
#include <iostream>
#include <cassert>

void test_atleta() {
    std::cout << "Testing Atleta..." << std::endl;
    
    Pais p("USA", "United States");
    Atleta a("Michael Phelps", "M", 1985, &p, 5);
    
    // Test Pessoa attributes
    assert(a.getNome() == "Michael Phelps");
    assert(a.getGenero() == "M");
    assert(a.getAnoNascimento() == 1985);
    assert(a.getPais()->getCodigo() == "USA");
    
    // Test Atleta specific attributes
    assert(a.getParticipacoes() == 5);
    a.setParticipacoes(6);
    assert(a.getParticipacoes() == 6);
    
    // Test Collections
    assert(a.getModalidades().empty());
    assert(a.getMedalhas().empty());
    
    Modalidade* m = new Modalidade("Natacao", "Verao", 200);
    a.addModalidade(m);
    assert(a.getModalidades().size() == 1);
    
    // Test CSV part
    // id,nome,genero,anoNascimento,pais_codigo,participacoes,modalidade_codes,medalha_ids
    std::string csv = a.toCSVString();
    // Verify basic presence of data
    assert(csv.find("Michael Phelps") != std::string::npos);
    assert(csv.find("USA") != std::string::npos);
    assert(csv.find("200") != std::string::npos); // Modalidade code
    
    delete m;
    std::cout << "Passed!" << std::endl;
}

int main(){
    test_atleta();
    std::cout << "\nAll Atleta tests passed!" << std::endl;
    return 0;
}
