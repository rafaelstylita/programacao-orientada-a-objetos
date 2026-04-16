#include "../src/headers/treinador.hpp"
#include "../src/headers/pais.hpp"
#include "../src/headers/atleta.hpp"
#include <iostream>
#include <cassert>

void test_treinador() {
    std::cout << "Testing Treinador..." << std::endl;
    
    Pais p("FRA", "Franca");
    Treinador t("Zidane", "M", 1972, &p);
    
    assert(t.getNome() == "Zidane");
    assert(t.getPais()->getNome() == "Franca");
    
    // Test Atletas list
    Atleta* a1 = new Atleta("Mbappe", "M", 1998, &p, 2);
    t.addAtleta(a1);
    
    assert(t.getAtletas().size() == 1);
    assert(t.getAtletas()[0]->getNome() == "Mbappe");
    
    // Test CSV
    // id,nome,genero,anoNascimento,pais_codigo,atleta_ids
    std::string csv = t.toCSVString();
    assert(csv.find("Zidane") != std::string::npos);
    // ID of athlete is dynamic, but we can verify it runs without crashing
    
    delete a1;
    std::cout << "Passed!" << std::endl;
}

int main(){
    test_treinador();
    std::cout << "\nAll Treinador tests passed!" << std::endl;
    return 0;
}
