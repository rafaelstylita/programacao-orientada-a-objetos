#include "../src/headers/pais.hpp"
#include "../src/headers/atleta.hpp"
#include "../src/headers/medalha.hpp"
#include <iostream>
#include <cassert>

void test_pais() {
    std::cout << "Testing Pais..." << std::endl;
    
    Pais p("BRA", "Brasil");
    
    assert(p.getCodigo() == "BRA");
    assert(p.getNome() == "Brasil");
    
    p.setNome("Brazil");
    assert(p.getNome() == "Brazil");
    
    // Test Vectors
    assert(p.getAtletas().empty());
    assert(p.getMedalhas().empty());
    
    // Add dummy objects (pointers)
    // In a real scenario, we'd need valid objects.
    // Since Pais stores pointers, we can pass nullptrs or valid objects.
    // Let's create proper objects to be safe.
    Atleta* a = new Atleta("Neymar", "M", 1992, &p, 3);
    p.addAtleta(a);
    assert(p.getAtletas().size() == 1);
    assert(p.getAtletas()[0]->getNome() == "Neymar");
    
    Modalidade* mod = new Modalidade("Futebol", "Verao", 100);
    Medalha* m = new Medalha("Ouro", mod, 2016);
    p.addMedalha(m);
    assert(p.getMedalhas().size() == 1);
    
    // Test CSV
    assert(p.toCSVString() == "BRA,Brazil");
    
    // Cleanup
    delete a;
    delete m;
    delete mod;
    
    std::cout << "Passed!" << std::endl;
}

int main(){
    test_pais();
    std::cout << "\nAll Pais tests passed!" << std::endl;
    return 0;
}
