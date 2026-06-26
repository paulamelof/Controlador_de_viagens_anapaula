// Sistema Controlador de Viagens
// LP1 - UFRN | Prof. Isaac Franco Fernandes
// Aluna: Ana Paula Evangelista Melo Freitas

#ifndef VIAGEM_H
#define VIAGEM_H

#include "Transporte.h"
#include "Passageiro.h"
#include "Trajeto.h"
#include <vector>


// Representa uma viagem entre duas cidades com um transporte e passageiros
class Viagem {
private:
    Transporte* transporte;
    std::vector<Passageiro*> passageiros;
    Cidade* origem;
    Cidade* destino;
    Trajeto* trajeto;
    Viagem *proxima; // proxima viagem da cadeia de conexoes

    double kmPercorridos;
    bool emAndamento;
    bool finalizada;

public:
    Viagem(Transporte* transporte, std::vector<Passageiro*> passageiros, Cidade* origem, Cidade* destino, Trajeto* trajeto); // Construtor: cria uma viagem com transporte, passageiros e trajeto
    void iniciarViagem(); // Inicia a viagem colocando transporte e passageiros em transito
    void avancarHoras(double horas); // Avanca o tempo da viagem em horas
    void relatarEstado(); // Exibe o estado atual da viagem no terminal
    bool isEmAndamento(); // Retorna se a viagem esta em andamento
    bool isFinalizada(); // Retorna se a viagem foi finalizada
    void setProxima(Viagem* v); // Define a proxima viagem da cadeia de conexoes
    Transporte* getTransporte(); // Retorna o transporte da viagem
    Cidade* getOrigem(); // Retorna a cidade de origem da viagem
    Cidade* getDestino(); // Retorna a cidade de destino da viagem
    std::vector<Passageiro*> getPassageiros(); // Retorna a lista de passageiros da viagem
    double getKmPercorridos(); // Retorna os km percorridos ate o momento
    void setKmPercorridos(double km); // Define os km percorridos (usado ao carregar dados salvos)
};

#endif