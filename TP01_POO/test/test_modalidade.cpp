#include "../src/headers/modalidade.hpp"
#include <iostream>
#include <cassert>
#include <string>

void test_constructors_and_getters() {
    std::cout << "Testing Modalidade Constructor and Getters..." << std::endl;
    Modalidade m("Futebol", "Olimpiadas de Verao", 101);
    
    assert(m.getNome() == "Futebol");
    assert(m.getEvento() == "Olimpiadas de Verao");
    assert(m.getCodigo() == 101);
    std::cout << "Passed!" << std::endl;
}

void test_setters() {
    std::cout << "Testing Modalidade Setters..." << std::endl;
    Modalidade m("Futebol", "Olimpiadas de Verao", 101);
    
    m.setNome("Volei");
    m.setEvento("Olimpiadas");
    m.setCodigo(102);
    
    assert(m.getNome() == "Volei");
    assert(m.getEvento() == "Olimpiadas");
    assert(m.getCodigo() == 102);
    std::cout << "Passed!" << std::endl;
}

void test_csv() {
    std::cout << "Testing Modalidade CSV generation..." << std::endl;
    Modalidade m("Natacao", "Verao", 200);
    std::string expected = "200,Natacao,Verao";
    assert(m.toCSVString() == expected);
    std::cout << "Passed!" << std::endl;
}

int main(){
    test_constructors_and_getters();
    test_setters();
    test_csv();
    
    std::cout << "\nDisplaying Data Example:" << std::endl;
    Modalidade m("Basquete", "Verao", 300);
    m.exibirDados();
    
    std::cout << "\nAll Modalidade tests passed!" << std::endl;
    return 0;
}
