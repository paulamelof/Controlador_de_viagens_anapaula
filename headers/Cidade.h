// Sistema Controlador de Viagens
// LP1 - UFRN | Prof. Isaac Franco Fernandes
// Aluna: Ana Paula Evangelista Melo Freitas

#ifndef CIDADE_H
#define CIDADE_H
#include <string>

// Representa uma cidade no sistema de viagens
class Cidade{
private:
    std::string nome;
    int visitas; // contador de vezes que um transporte chegou aqui

public: 
    Cidade(std::string nome); // Construtor: cria uma cidade com o nome informado
    std::string getNome(); // Retorna o nome da cidade
    int getVisitas(); // Retorna quantas vezes a cidade foi visitada
    void registrarVisita(); // Incrementa o contador de visitas
    void exibir(); // Exibe as informacoes da cidade no terminal
};

#endif