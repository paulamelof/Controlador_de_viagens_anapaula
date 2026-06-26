// Sistema Controlador de Viagens
// LP1 - UFRN | Prof. Isaac Franco Fernandes
// Aluna: Ana Paula Evangelista Melo Freitas

#ifndef TRAJETO_H
#define TRAJETO_H
#include "Cidade.h"

// Representa uma ligacao direta entre duas cidades
class Trajeto{
private:
    Cidade* origem;
    Cidade* destino;
    char tipo; // 'A' para Aquatico, 'T' para Terrestre
    int distancia;
public:
    Trajeto(Cidade* origem, Cidade* destino, char tipo, int distancia); // Construtor: cria um trajeto entre duas cidades com tipo e distancia
    Cidade* getOrigem(); // Retorna a cidade de origem do trajeto
    Cidade* getDestino(); // Retorna a cidade de destino do trajeto
    char getTipo(); // Retorna o tipo do trajeto ('A' ou 'T')
    int getDistancia(); // Retorna a distancia em km entre as cidades
    void exibir(); // Exibe as informacoes do trajeto no terminal
};

#endif
