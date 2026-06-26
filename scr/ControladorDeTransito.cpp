// Sistema Controlador de Viagens
// LP1 - UFRN | Prof. Isaac Franco Fernandes
// Aluna: Ana Paula Evangelista Melo Freitas

#include "../headers/ControladorDeTransito.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

void ControladorDeTransito::cadastrarCidade(string nome){
    if (buscarCidade(nome) != nullptr){
        cout<< "Cidade " << nome << " ja foi cadastrada antes!" << endl;
        return;
    }
    Cidade* c = new Cidade(nome);
    cidades.push_back(c);
    cout << "Cidade " << nome << " cadastrada!" << endl;
}

Cidade* ControladorDeTransito::buscarCidade(string nome){
    for (auto& c : cidades){
        if (c->getNome() == nome){
            return c;
        }
    }
    return nullptr;
}

void ControladorDeTransito::cadastrarTrajeto(string nomeOrigem, string nomeDestino, char tipo, int distancia) {
    Cidade* origem = buscarCidade(nomeOrigem);
    Cidade* destino = buscarCidade(nomeDestino);

    if (origem == nullptr) {
        cout << "Cidade de origem " << nomeOrigem << " nao encontrada." << endl;
        return;
    }

    if (destino == nullptr) {
        cout << "Cidade de destino " << nomeDestino << " nao encontrada." << endl;
        return;
    }

    for (auto& t : trajetos) {
        if (t->getOrigem() == origem && t->getDestino() == destino && t->getTipo() == tipo) {
            cout << "Trajeto " << nomeOrigem << " -> " << nomeDestino << " ja existe!" << endl;
            return;
        }
    }

    Trajeto* t = new Trajeto(origem, destino, tipo, distancia);
    trajetos.push_back(t);
    cout  << "Trajeto " << nomeOrigem << " -> " << nomeDestino << " cadastrado!" << endl;
}

void ControladorDeTransito::cadastrarTransporte(string nome, char tipo, int capacidade, int velocidade, int distancia_entre_descansos, int tempo_de_descanso, string localAtual){
    if (buscarTransporte(nome) != nullptr){
        cout<< "Transporte " << nome << " ja foi cadastrada antes!" << endl;
        return;
    }   
    
    Cidade* cidade = buscarCidade(localAtual);
    if(cidade == nullptr) {
        cout << "Cidade de origem " << localAtual << " nao encontrada." << endl;
        return;
    }

    Transporte* t = new Transporte(nome, tipo, capacidade, velocidade, distancia_entre_descansos, tempo_de_descanso, cidade);
    transportes.push_back(t);
    cout << "Transporte " << nome << " cadastrado em " << localAtual << "!" << endl;
}

void ControladorDeTransito::cadastrarPassageiro(string nome, string localAtual){

    Cidade* cidade = buscarCidade(localAtual);

    if(cidade == nullptr){
        cout << "Cidade de origem " << localAtual << " nao encontrada." << endl;
        return;
    }

    Passageiro* p = new Passageiro(nome, cidade);
    passageiros.push_back(p);
    cout << "Passageiro " << nome << " cadastrado em " << localAtual << "!" << endl;
}

Transporte* ControladorDeTransito::buscarTransporte(string nome){
    for (auto& t : transportes){
        if (t->getNome() == nome){
            return t;
        }
    }
    return nullptr;
}

Passageiro* ControladorDeTransito::buscarPassageiro(string nome){
    for (auto& p : passageiros){
        if (p->getNome() == nome){
            return p;
        }
    }
    return nullptr;
}

void ControladorDeTransito::iniciarViagem(string nomeTransporte, vector<string> nomesPassageiros, string nomeOrigem, string nomeDestino){
    Transporte* transporte = buscarTransporte(nomeTransporte);
    if(transporte == nullptr){
        cout << "Transporte " << nomeTransporte << " nao encontrado." << endl;
        return;
    }

    Cidade* origem = buscarCidade(nomeOrigem);
    if (origem == nullptr) {
        cout << "Cidade de origem " << nomeOrigem << " nao encontrada." << endl;
        return;
    }

    if (transporte->getLocalAtual() == nullptr) {
        cout << "Transporte " << nomeTransporte << " ja esta em transito." << endl;
        return;
    }

    if (transporte->getLocalAtual() != origem) {
        cout << "Transporte " << nomeTransporte << " nao esta em " << nomeOrigem
             << ", esta em " << transporte->getLocalAtual()->getNome() << "." << endl;
        return;
    }

    Cidade* destino = buscarCidade(nomeDestino);
    if (destino == nullptr) {
        cout << "Cidade de destino " << nomeDestino << " nao encontrada." << endl;
        return;
    }

    vector<Passageiro*> passageirosViagem;
    for (auto& nome : nomesPassageiros) {
    Passageiro* p = buscarPassageiro(nome);
        if (p == nullptr) {
            cout << "Passageiro " << nome << " nao encontrado." << endl;
            continue;
        }

        if (p->getLocalAtual() != origem) {
            if (p->getLocalAtual() == nullptr) {
                cout << "Passageiro " << nome << " ja esta em transito." << endl;
            } else {
                cout << "Passageiro " << nome << " nao esta em " << nomeOrigem
                    << ", esta em " << p->getLocalAtual()->getNome() << "." << endl;
            }
            continue;
        }
        passageirosViagem.push_back(p);
    }


    if (passageirosViagem.empty()) {
        cout << "Nenhum passageiro valido para a viagem." << endl;
        return;
    }

    vector<Trajeto*> rota = encontrarRota(origem, destino, transporte->getTipo());
    if (rota.empty()) {
            cout << "Nenhuma rota encontrada de " << nomeOrigem << " ate " << nomeDestino << "." << endl;
            return;
        }

        cout << "Rota encontrada com " << rota.size() << " trecho(s)." << endl;

        Viagem* primeira = nullptr;
        Viagem* anterior = nullptr;

        for (auto& trecho : rota) {
            Viagem* v = new Viagem(transporte, passageirosViagem, trecho->getOrigem(), trecho->getDestino(), trecho);
            viagens.push_back(v);

            if (anterior != nullptr) {
                anterior->setProxima(v);
            } else {
                primeira = v;
            }
            anterior = v;
        }

        primeira->iniciarViagem();
}

void ControladorDeTransito::avancarHoras(double horas) {
    for (auto& v : viagens) {
        if (v->isEmAndamento()) {
            v->avancarHoras(horas);
        }
    }
}


void ControladorDeTransito::relatarPassageiros() {
    cout << "\n=== Passageiros ===" << endl;
    for (auto& p : passageiros) {
        cout << p->getNome() << ": ";
        if (p->getLocalAtual() == nullptr) {

            for (auto& v : viagens) {
                if (!v->isEmAndamento()) continue;
                for (auto& pv : v->getPassageiros()) {
                    if (pv == p) {
                        cout << "Em transito | "
                             << v->getOrigem()->getNome()
                             << " -> " << v->getDestino()->getNome()
                             << " | Transporte: " << v->getTransporte()->getNome();
                        break;
                    }
                }
            }
            cout << endl;
        } else {
            cout << p->getLocalAtual()->getNome() << endl;
        }
    }
}

void ControladorDeTransito::relatarTransportes() {
    cout << "\n=== Transportes ===" << endl;
    for (auto& t : transportes) {
        cout << t->getNome() << ": ";
        if (t->getLocalAtual() == nullptr) {
            cout << "Em transito" << endl;
        } else {
            cout << t->getLocalAtual()->getNome() << endl;
        }
    }
}

void ControladorDeTransito::relatarViagensandamento() {
    cout << "\n=== Viagens em Andamento ===" << endl;
    bool alguma = false;

    for (auto& v : viagens) {
        if (v->isEmAndamento()) {
            v->relatarEstado();
            alguma = true;
        }
    }

    if (!alguma) {
        cout << "Nenhuma viagem em andamento." << endl;
    }
}

void ControladorDeTransito::listarPassageirosNaCidade(string nomeCidade) {
    cout << "\nPassageiros em " << nomeCidade << ":" << endl;
    for (auto& p : passageiros) {
        if (p->getLocalAtual() != nullptr && p->getLocalAtual()->getNome() == nomeCidade) {
            cout << "  - " << p->getNome() << endl;
        }
    }
}

vector<Trajeto*> ControladorDeTransito::encontrarRota(Cidade* origem, Cidade* destino, char tipo) {

    queue<pair<Cidade*, vector<Trajeto*>>> fila;
    vector<Cidade*> visitadas;

    fila.push({origem, {}});
    visitadas.push_back(origem);

    while (!fila.empty()) {
        auto atual = fila.front();
        fila.pop();

        Cidade* cidadeAtual = atual.first;
        vector<Trajeto*> caminho = atual.second;

        for (auto& t : trajetos) {
            if (t->getOrigem() != cidadeAtual) continue;
            if (t->getTipo() != tipo) continue;

            Cidade* proxima = t->getDestino();

            bool jaVisitou = false;
            for (auto& v : visitadas) {
                if (v == proxima) { jaVisitou = true; break; }
            }
            if (jaVisitou) continue;

            vector<Trajeto*> novoCaminho = caminho;
            novoCaminho.push_back(t);

            if (proxima == destino) {
                return novoCaminho;
            }

            visitadas.push_back(proxima);
            fila.push({proxima, novoCaminho});
        }
    }

    return {}; 
}

void ControladorDeTransito::relatarCidadesMaisVisitadas() {
    cout << "\n=== Cidades Mais Visitadas ===" << endl;

    vector<Cidade*> ordenadas = cidades;
    for (int i = 0; i < ordenadas.size(); i++) {
        for (int j = i+1; j < ordenadas.size(); j++) {
            if (ordenadas[j]->getVisitas() > ordenadas[i]->getVisitas()) {
                Cidade* temp = ordenadas[i];
                ordenadas[i] = ordenadas[j];
                ordenadas[j] = temp;
            }
        }
    }

    for (int i = 0; i < ordenadas.size(); i++) {
        cout << i+1 << ". " << ordenadas[i]->getNome() 
             << " - " << ordenadas[i]->getVisitas() << " visita(s)" << endl;
    }
}

void ControladorDeTransito::salvarDados(){

    ofstream fileCidades("dados/cidades.txt");
    for (auto& c : cidades) {
        fileCidades << c->getNome() << "|" << c->getVisitas() << "\n";
    }
    fileCidades.close();

    ofstream fileTrajetos("dados/trajetos.txt");
    for (auto& t : trajetos) {
        fileTrajetos << t->getOrigem()->getNome() << "|"
                     << t->getDestino()->getNome() << "|"
                     << t->getTipo() << "|"
                     << t->getDistancia() << "\n";
    }
    fileTrajetos.close();

    ofstream fileTransportes("dados/transportes.txt");
    for (auto& t : transportes) {
        string local = (t->getLocalAtual() != nullptr) 
                       ? t->getLocalAtual()->getNome() 
                       : "EM_TRANSITO";
        fileTransportes << t->getNome() << "|"
                        << t->getTipo() << "|"
                        << t->getCapacidade() << "|"
                        << t->getVelocidade() << "|"
                        << t->getDistanciaEntreDescansos() << "|"
                        << t->getTempoDescanso() << "|"
                        << local << "\n";
    }
    fileTransportes.close();

    ofstream filePassageiros("dados/passageiros.txt");
    for (auto& p : passageiros) {
        string local = (p->getLocalAtual() != nullptr) 
                       ? p->getLocalAtual()->getNome() 
                       : "EM_TRANSITO";
        filePassageiros << p->getNome() << "|" << local << "\n";
    }
    filePassageiros.close();

    ofstream fileViagens("dados/viagens.txt");
    for (auto& v : viagens) {
        if (v->isEmAndamento()) {
            fileViagens << v->getTransporte()->getNome() << "|"
                        << v->getKmPercorridos() << "|"
                        << v->getOrigem()->getNome() << "|"
                        << v->getDestino()->getNome() << "|";

            vector<Passageiro*> pass = v->getPassageiros();
            for (size_t i = 0; i < pass.size(); i++) {
                if (i > 0) fileViagens << ",";
                fileViagens << pass[i]->getNome();
            }
            fileViagens << "\n";
        }
    }
    fileViagens.close();

    cout << "Dados salvos!" << endl;
}

void ControladorDeTransito::carregarDados() {
    ifstream fileCidades("dados/cidades.txt");
    if (fileCidades.is_open()) {
        string linha;
        while (getline(fileCidades, linha)) {
            int pos = linha.find("|");
            string nome = linha.substr(0, pos);
            int visitas = stoi(linha.substr(pos + 1));
            Cidade* c = new Cidade(nome);
            for (int i = 0; i < visitas; i++) c->registrarVisita();
            cidades.push_back(c);
        }
        fileCidades.close();
    }

    ifstream fileTrajetos("dados/trajetos.txt");
    if (fileTrajetos.is_open()) {
        string linha;
        while (getline(fileTrajetos, linha)) {
            int p1 = linha.find("|");
            int p2 = linha.find("|", p1 + 1);
            int p3 = linha.find("|", p2 + 1);
            string nomeOrigem = linha.substr(0, p1);
            string nomeDestino = linha.substr(p1 + 1, p2 - p1 - 1);
            char tipo = linha[p2 + 1];
            int distancia = stoi(linha.substr(p3 + 1));
            Cidade* origem = buscarCidade(nomeOrigem);
            Cidade* destino = buscarCidade(nomeDestino);
            if (origem && destino) {
                trajetos.push_back(new Trajeto(origem, destino, tipo, distancia));
            }
        }
        fileTrajetos.close();
    }

    ifstream fileTransportes("dados/transportes.txt");
    if (fileTransportes.is_open()) {
        string linha;
        while (getline(fileTransportes, linha)) {
            int p1 = linha.find("|");
            int p2 = linha.find("|", p1 + 1);
            int p3 = linha.find("|", p2 + 1);
            int p4 = linha.find("|", p3 + 1);
            int p5 = linha.find("|", p4 + 1);
            int p6 = linha.find("|", p5 + 1);
            string nome = linha.substr(0, p1);
            char tipo = linha[p1 + 1];
            int cap = stoi(linha.substr(p2 + 1, p3 - p2 - 1));
            int vel = stoi(linha.substr(p3 + 1, p4 - p3 - 1));
            int distDesc = stoi(linha.substr(p4 + 1, p5 - p4 - 1));
            int tempDesc = stoi(linha.substr(p5 + 1, p6 - p5 - 1));
            string localStr = linha.substr(p6 + 1);
            Cidade* local = (localStr == "EM_TRANSITO") ? nullptr : buscarCidade(localStr);
            transportes.push_back(new Transporte(nome, tipo, cap, vel, distDesc, tempDesc, local));
        }
        fileTransportes.close();
    }

    ifstream filePassageiros("dados/passageiros.txt");
    if (filePassageiros.is_open()) {
        string linha;
        while (getline(filePassageiros, linha)) {
            int pos = linha.find("|");
            string nome = linha.substr(0, pos);
            string localStr = linha.substr(pos + 1);
            Cidade* local = (localStr == "EM_TRANSITO") ? nullptr : buscarCidade(localStr);
            passageiros.push_back(new Passageiro(nome, local));
        }
        filePassageiros.close();
    }

    ifstream fileViagens("dados/viagens.txt");
    if (fileViagens.is_open()) {
        string linha;
        while (getline(fileViagens, linha)) {
            if (linha.empty()) continue; 

            int p1 = linha.find("|");
            int p2 = linha.find("|", p1 + 1);
            int p3 = linha.find("|", p2 + 1);
            int p4 = linha.find("|", p3 + 1);

            string nomeTransporte = linha.substr(0, p1);
            double kmPercorridos = stod(linha.substr(p1 + 1, p2 - p1 - 1));
            string nomeOrigem = linha.substr(p2 + 1, p3 - p2 - 1);
            string nomeDestino = linha.substr(p3 + 1, p4 - p3 - 1);
            string passageirosStr = linha.substr(p4 + 1);

            Transporte* transporte = buscarTransporte(nomeTransporte);
            Cidade* origem = buscarCidade(nomeOrigem);
            Cidade* destino = buscarCidade(nomeDestino);

            if (!transporte || !origem || !destino) continue;

            Trajeto* trajeto = nullptr;
            for (auto& t : trajetos) {
                if (t->getOrigem() == origem && t->getDestino() == destino) {
                    trajeto = t;
                    break;
                }
            }
            if (!trajeto) continue;

            vector<Passageiro*> passageirosViagem;
            stringstream ss(passageirosStr);
            string nomeP;
            while (getline(ss, nomeP, ',')) {
                Passageiro* p = buscarPassageiro(nomeP);
                if (p) passageirosViagem.push_back(p);
            }

            Viagem* v = new Viagem(transporte, passageirosViagem, origem, destino, trajeto);
            v->iniciarViagem();
            v->setKmPercorridos(kmPercorridos);
            viagens.push_back(v);
        }
        fileViagens.close();
    }

    cout << "Dados carregados!" << endl;
}

void ControladorDeTransito::listarTrajetos() {
    cout << "\n=== Trajetos ===" << endl;
    for (auto& t : trajetos) {
        t->exibir();
    }
}