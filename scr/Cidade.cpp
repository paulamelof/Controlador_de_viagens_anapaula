// Sistema Controlador de Viagens
// LP1 - UFRN | Prof. Isaac Franco Fernandes
// Aluna: Ana Paula Evangelista Melo Freitas

#include "../headers/Cidade.h"
#include <iostream>

using namespace std;
Cidade::Cidade(string nome){
    this->nome = nome;
    this->visitas = 0;
}

string Cidade::getNome(){
    return nome;

}

int Cidade::getVisitas() {
    return visitas;
}

void Cidade::registrarVisita() {
    visitas++;
}

void Cidade::exibir(){
    cout << " | Cidade: " << nome << endl;
}