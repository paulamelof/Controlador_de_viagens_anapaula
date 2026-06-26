// Sistema Controlador de Viagens
// LP1 - UFRN | Prof. Isaac Franco Fernandes
// Aluna: Ana Paula Evangelista Melo Freitas

#ifndef CONTROLADORDETRANSITO_H
#define CONTROLADORDETRANSITO_H

#include "Transporte.h"
#include "Passageiro.h"
#include "Trajeto.h"
#include "Viagem.h"
#include <queue>
#include <vector>

// Gerencia todo o sistema de viagens: cidades, trajetos, transportes, passageiros e viagens
class ControladorDeTransito{
private:
    std::vector<Cidade*> cidades;
    std::vector<Trajeto*> trajetos;
    std::vector<Transporte*> transportes;
    std::vector<Passageiro*> passageiros;
    std::vector<Viagem*> viagens;
    
    std::vector<Trajeto*> encontrarRota(Cidade* origem, Cidade* destino, char tipo);// Encontra a melhor rota entre duas cidades usando BFS

    Cidade* buscarCidade(std::string nome); // Busca uma cidade pelo nome, retorna nullptr se nao encontrar
    Transporte* buscarTransporte(std::string nome); // Busca um transporte pelo nome, retorna nullptr se nao encontrar
    Passageiro* buscarPassageiro(std::string nome); // Busca um passageiro pelo nome, retorna nullptr se nao encontrar
public:

    void cadastrarCidade(std::string nome); // Cadastra uma nova cidade no sistema
    void cadastrarTrajeto(std::string nomeOrigem, std::string nomeDestino, char tipo, int distancia);  // Cadastra um novo trajeto entre duas cidades
    void cadastrarTransporte(std::string nome, char tipo, int capacidade, int velocidade, int distancia_entre_descansos, int tempo_de_descanso, std::string localAtual); // Cadastra um novo transporte no sistema
    void cadastrarPassageiro(std::string nome, std::string localAtual); // Cadastra um novo passageiro no sistema
    void iniciarViagem(std::string nomeTransporte, std::vector<std::string> nomesPassageiros, std::string nomeOrigem, std::string nomeDestino); // Inicia uma viagem com o transporte e passageiros escolhidos
    void avancarHoras(double horas); // Avanca o tempo de todas as viagens em andamento
    void relatarPassageiros(); // Exibe a localizacao atual de todos os passageiros
    void relatarTransportes(); // Exibe a localizacao atual de todos os transportes
    void relatarViagensandamento(); // Exibe todas as viagens em andamento
    void listarPassageirosNaCidade(std::string nomeCidade); // Lista os passageiros que estao em uma cidade especifica
    void relatarCidadesMaisVisitadas(); // Exibe as cidades ordenadas por numero de visitas
    void salvarDados(); // Salva todos os dados do sistema em arquivos txt
    void carregarDados(); // Carrega os dados salvos dos arquivos txt
    void listarTrajetos(); // Lista todos os trajetos cadastrados
};



#endif