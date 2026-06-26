// Sistema Controlador de Viagens
// LP1 - UFRN | Prof. Isaac Franco Fernandes
// Aluna: Ana Paula Evangelista Melo Freitas

#ifndef PASSAGEIRO_H
#define PASSAGEIRO_H
#include "Cidade.h"
#include <string>

// Representa um passageiro que pode embarcar em viagens
class Passageiro {
private:
    std::string nome;
    Cidade* localAtual;
public:
    Passageiro(std::string nome, Cidade* localAtual); // Construtor: cria um passageiro com nome e cidade inicial
    std::string getNome(); // Retorna o nome do passageiro
    Cidade* getLocalAtual(); // Retorna a cidade onde o passageiro esta (nullptr se em transito)
    void setLocalAtual(Cidade* local); // Atualiza a cidade atual do passageiro
};

#endif