// Sistema Controlador de Viagens
// LP1 - UFRN | Prof. Isaac Franco Fernandes
// Aluna: Ana Paula Evangelista Melo Freitas

#include "../headers/Passageiro.h"
#include <iostream>

using namespace std;

Passageiro::Passageiro(string nome, Cidade* localAtual){
    this->nome =nome;
    this->localAtual =localAtual;
}

string Passageiro::getNome(){
    return nome;
}

Cidade* Passageiro::getLocalAtual(){
    return localAtual;
}
void Passageiro::setLocalAtual(Cidade* local){
    localAtual = local;
}