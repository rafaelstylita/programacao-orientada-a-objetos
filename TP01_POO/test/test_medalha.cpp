#include "../src/headers/medalha.hpp"
#include "../src/headers/modalidade.hpp"
#include <iostream>
#include <cassert>

void test_medalha() {
    std::cout << "Testing Medalha..." << std::endl;
    
    Modalidade mod("Tenis", "Verao", 500);
    Medalha med("Ouro", &mod, 2024);
    
    // Test Getters
    assert(med.getTipo() == "Ouro");
    assert(med.getAno() == 2024);
    assert(med.getModalidade()->getCodigo() == 500);
    
    // Test Setters
    med.setTipo("Prata");
    med.setAno(2020);
    
    assert(med.getTipo() == "Prata");
    assert(med.getAno() == 2020);
    
    // Test CSV
    // ID is auto-generated, so we just check if it contains the other data
    std::string csv = med.toCSVString();
    // format: id,tipo,modalidade_codigo,ano
    // We can't predict ID easily without mocking static, but we can check the suffix
    std::string expectedSuffix = ",Prata,500,2020";
    assert(csv.find(expectedSuffix) != std::string::npos);
    
    std::cout << "Passed!" << std::endl;
}

int main(){
    test_medalha();
    
    std::cout << "\nDisplaying Medalha Example:" << std::endl;
    Modalidade mod("Judo", "Verao", 600);
    Medalha med("Bronze", &mod, 2016);
    med.exibirDados();

    std::cout << "\nAll Medalha tests passed!" << std::endl;
    return 0;
}
