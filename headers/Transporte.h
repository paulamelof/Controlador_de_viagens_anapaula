// Sistema Controlador de Viagens
// LP1 - UFRN | Prof. Isaac Franco Fernandes
// Aluna: Ana Paula Evangelista Melo Freitas

#ifndef TRANSPORTE_H
#define TRANSPORTE_H
#include "Cidade.h"
#include <string>

// Representa um meio de transporte que realiza viagens entre cidades
class Transporte{
private:
    std::string nome;
    char tipo; 
    int capacidade; 
    int velocidade; 
    int distancia_entre_descansos; 
    int tempo_de_descanso; 
    int tempo_de_descanso_atual;
    Cidade* localAtual;
    double kmRodadosDesdeDescanso;

public:
    Transporte(std::string nome, char tipo, int capacidade, int velocidade, int distancia_entre_descansos, int tempo_de_descanso,  Cidade* localAtual); // Construtor: cria um transporte com todas as suas caracteristicas
    std::string getNome(); // Retorna o nome do transporte
    char getTipo(); // Retorna o tipo do transporte ('A' ou 'T')
    int getCapacidade(); // Retorna a capacidade maxima de passageiros
    int getVelocidade(); // Retorna a velocidade em km/h
    int getDistanciaEntreDescansos(); // Retorna a distancia maxima antes de precisar descansar
    int getTempoDescanso(); // Retorna o tempo total de descanso em horas
    int getTempoDescansoAtual(); // Retorna o tempo de descanso restante atual
    Cidade* getLocalAtual(); // Retorna a cidade onde o transporte esta atualmente (nullptr se em transito)
    void setLocalAtual(Cidade* local); // Atualiza a cidade atual do transporte
    double getKmRodadosDesdeDescanso(); // Retorna os km rodados desde o ultimo descanso
    void setKmRodadosDesdeDescanso(double km); // Atualiza os km rodados desde o ultimo descanso
    void setTempoDescansoAtual(int horas); // Atualiza o tempo de descanso atual
};

#endif