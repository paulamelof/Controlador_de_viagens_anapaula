// Sistema Controlador de Viagens
// LP1 - UFRN | Prof. Isaac Franco Fernandes
// Aluna: Ana Paula Evangelista Melo Freitas

#include "../headers/ControladorDeTransito.h"
#include <iostream>

using namespace std;

int main() {
    ControladorDeTransito controlador;
    controlador.carregarDados();
    int opcao;

    do {
        cout << "\n==============================" << endl;
        cout << "   Controlador de Viagens" << endl;
        cout << "==============================" << endl;
        cout << "1. Cadastrar Cidade" << endl;
        cout << "2. Cadastrar Trajeto" << endl;
        cout << "3. Cadastrar Transporte" << endl;
        cout << "4. Cadastrar Passageiro" << endl;
        cout << "5. Iniciar Viagem" << endl;
        cout << "6. Avancar Horas" << endl;
        cout << "7. Ver Passageiros" << endl;
        cout << "8. Ver Transportes" << endl;
        cout << "9. Ver Viagens em Andamento" << endl;
        cout << "10. Cidades Mais Visitadas" << endl;
        cout << "11. Listar Trajetos" << endl;
        cout << "0. Sair" << endl;
        cout << "==============================" << endl;
        cout << "Opcao: ";
        cin >> opcao;
        cin.ignore();
        cout << endl;

        if (opcao == 1){
            string continuar = "s";
            while (continuar == "s"){
                string nome;
                cout << "Nome da cidade: ";
                getline(cin, nome);
                controlador.cadastrarCidade(nome);
                cout << "Cadastrar outra cidade? (s/n): ";
                getline(cin,continuar);
            }
        } else if (opcao == 2){
            string continuar = "s";
            while (continuar == "s") {
                string origem, destino;
                char tipo;
                int distancia;
                cout << "Cidade de origem: ";
                getline(cin, origem);
                cout << "Cidade de destino: ";
                getline(cin, destino);
                cout << "Tipo (A=Aquatico / T=Terrestre): ";
                cin >> tipo;
                cin.ignore();
                cout << "Distancia (km): ";
                cin >> distancia;
                cin.ignore();
                controlador.cadastrarTrajeto(origem, destino, tipo, distancia);
                cout << "Cadastrar outro trajeto? (s/n): ";
                getline(cin, continuar);
            }
        } else if (opcao == 3){
            string continuar = "s";
            while (continuar == "s") {
                string nome, cidade;
                char tipo;
                int capacidade, velocidade, distancia_entre_descansos, tempo_de_descanso;
                cout << "Nome do transporte: ";
                getline(cin, nome);
                cout << "Tipo (A=Aquatico / T=Terrestre): ";
                cin >> tipo;
                cin.ignore();
                cout << "Capacidade: ";
                cin >> capacidade;
                cin.ignore();
                cout << "Velocidade (km/h): ";
                cin >> velocidade;
                cin.ignore();
                cout << "Distancia entre descansos (km): ";
                cin >> distancia_entre_descansos;
                cin.ignore();
                cout << "Tempo de descanso (horas): ";
                cin >> tempo_de_descanso;
                cin.ignore();
                cout << "Cidade inicial: ";
                getline(cin, cidade);
                controlador.cadastrarTransporte(nome, tipo, capacidade, velocidade, distancia_entre_descansos, tempo_de_descanso, cidade);
                cout << "Cadastrar outro transporte? (s/n): ";
                getline(cin, continuar);
            }
        } else if (opcao == 4) {
            string continuar = "s";
            while (continuar == "s") {
                string nome, cidade;
                cout << "Nome do passageiro: ";
                getline(cin, nome);
                cout << "Cidade inicial: ";
                getline(cin, cidade);
                controlador.cadastrarPassageiro(nome, cidade);
                cout << "Cadastrar outro passageiro? (s/n): ";
                getline(cin, continuar);
            }

        } else if (opcao == 5) {
            string transporte, origem, destino, nomeP;
            vector<string> passageiros;
            cout << "Nome do transporte: ";
            getline(cin, transporte);
            cout << "Cidade de origem: ";
            getline(cin, origem);
            cout << "Cidade de destino: ";
            getline(cin, destino);


            controlador.listarPassageirosNaCidade(origem);

            string continuar = "s";
            while (continuar == "s") {
                cout << "Nome do passageiro: ";
                getline(cin, nomeP);
                
                passageiros.push_back(nomeP);
                cout << "Adicionar mais? (s/n): ";
                getline(cin, continuar);
            }
            controlador.iniciarViagem(transporte, passageiros, origem, destino);

        } else if (opcao == 6) {
            double horas;
            cout << "Quantas horas avancar: ";
            cin >> horas;
            cin.ignore();
            controlador.avancarHoras(horas);

        } else if (opcao == 7) {
            controlador.relatarPassageiros();

        } else if (opcao == 8) {
            controlador.relatarTransportes();

        } else if (opcao == 9) {
            controlador.relatarViagensandamento();

        } else if (opcao == 10) {
            controlador.relatarCidadesMaisVisitadas();
        } else if (opcao == 11) {
            controlador.listarTrajetos();
        } else if (opcao == 0) {
            controlador.salvarDados(); 
            cout << "ENCERRANDO O SISTEMA" << endl;

        } else {
            cout << "Opcao invalida." << endl;
        }

    } while (opcao != 0);

    return 0;
}