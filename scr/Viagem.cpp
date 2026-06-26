// Sistema Controlador de Viagens
// LP1 - UFRN | Prof. Isaac Franco Fernandes
// Aluna: Ana Paula Evangelista Melo Freitas

#include "../headers/Viagem.h"
#include <iostream>

using namespace std;

Viagem::Viagem(Transporte* transporte, vector<Passageiro*> passageiros, Cidade* origem, Cidade* destino, Trajeto* trajeto){
    this->transporte = transporte;
    this->passageiros = passageiros;
    this->origem = origem;
    this->destino = destino;
    this->trajeto = trajeto;
    this->proxima = nullptr;
    this->kmPercorridos = 0;
    this->emAndamento = false;
    this->finalizada = false;
}

void Viagem::iniciarViagem() {
    emAndamento = true;

    transporte->setLocalAtual(nullptr);
    for (auto& p : passageiros) {
        p->setLocalAtual(nullptr);
    }

    std::cout << ">> Viagem iniciada: " << origem->getNome()
              << " -> " << destino->getNome()
              << " com " << transporte->getNome() << std::endl;
}

void Viagem::avancarHoras(double horas) {
    if (!emAndamento || finalizada) return;

    double kmAndados = horas * transporte->getVelocidade();
    kmPercorridos += kmAndados;

    if (kmPercorridos >= trajeto->getDistancia()) {
        finalizada = true;
        emAndamento = false;
        transporte->setLocalAtual(destino);
        destino->registrarVisita();

        if (proxima == nullptr) {
            for (auto& p : passageiros) {
                p->setLocalAtual(destino);
            }
            cout << ">> Chegada final em " << destino->getNome() << "!" << endl;
        } else {
            cout << ">> Conexao em " << destino->getNome() << "!" << endl;
            proxima->iniciarViagem();
        }
    }
}

bool Viagem::isEmAndamento(){
    return emAndamento;
}

bool Viagem::isFinalizada(){
    return finalizada;
}

void Viagem::setProxima(Viagem* v){
    proxima = v;
}

Transporte* Viagem::getTransporte() { return transporte; }
Cidade* Viagem::getOrigem() { return origem; }
Cidade* Viagem::getDestino() { return destino; }
vector<Passageiro*> Viagem::getPassageiros() { return passageiros; }

void Viagem::relatarEstado() {
    if (!emAndamento && !finalizada) {
        cout << "  [Aguardando inicio] " << origem->getNome()
             << " -> " << destino->getNome() << endl;
        return;
    }

    cout << "  " << origem->getNome() << " -> " << destino->getNome()
         << " | " << transporte->getNome()
         << " | " << kmPercorridos << "/" << trajeto->getDistancia() << " km";

    if (finalizada) {
        cout << " [CHEGOU]";
    }

    cout << endl;

    cout << "    Passageiros: ";
    for (size_t i = 0; i < passageiros.size(); i++) {
        if (i > 0) cout << ", ";
        cout << passageiros[i]->getNome();
    }
    cout << endl;
}

double Viagem::getKmPercorridos() {
    return kmPercorridos;
}

void Viagem::setKmPercorridos(double km) {
    kmPercorridos = km;
}