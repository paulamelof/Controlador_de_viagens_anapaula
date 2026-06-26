// Sistema Controlador de Viagens
// LP1 - UFRN | Prof. Isaac Franco Fernandes
// Aluna: Ana Paula Evangelista Melo Freitas

#include "../headers/Trajeto.h"
#include <iostream>

using namespace std;

Trajeto::Trajeto(Cidade* origem, Cidade* destino, char tipo, int distancia){
    this->origem = origem;
    this->destino = destino;
    this->tipo = tipo;
    this->distancia = distancia;
}

Cidade* Trajeto::getOrigem(){
    return origem;
}

Cidade* Trajeto::getDestino(){
    return destino;
}

char Trajeto::getTipo(){
    return tipo;
}

int Trajeto::getDistancia(){
    return distancia;
}

void Trajeto::exibir(){
    cout << origem->getNome() << " -> " << destino->getNome()
         << " | Tipo: " << tipo
         << " | Distancia: " << distancia << " km" << endl;
}
