# Sistema Controlador de Viagens

Trabalho desenvolvido para a disciplina de Linguagem de Programação 1 da Universidade Federal do Rio Grande do Norte (UFRN).

**Aluna:** Ana Paula Evangelista Melo Freitas  
**Professor:** Isaac Franco Fernandes

---

## Descrição

Sistema de controle de viagens desenvolvido em C++ com orientação a objetos. Permite o cadastro de cidades, trajetos, transportes e passageiros, além de simular viagens entre cidades com suporte a conexões e persistência de dados.

---

## Como Compilar

Dentro da pasta do projeto, execute no terminal:

```bash
g++ -std=c++17 scr/*.cpp -o viagens
```

## Como Executar

```bash
./viagens
```

Os dados são carregados automaticamente ao iniciar e salvos ao sair (opção 0).

---

## Estrutura do Projeto

Controlador_de_viagens_anapaula/

├── headers/

│   ├── Cidade.h

│   ├── Trajeto.h

│   ├── Transporte.h

│   ├── Passageiro.h

│   ├── Viagem.h

│   └── ControladorDeTransito.h

├── scr/

│   ├── Cidade.cpp

│   ├── Trajeto.cpp

│   ├── Transporte.cpp

│   ├── Passageiro.cpp

│   ├── Viagem.cpp

│   ├── ControladorDeTransito.cpp

│   └── main.cpp

├── dados/

│   ├── cidades.txt

│   ├── trajetos.txt

│   ├── transportes.txt

│   ├── passageiros.txt

│   └── viagens.txt

└── README.md

---

## Funcionalidades

- Cadastro de cidades, trajetos, transportes e passageiros com validações
- Verificação de disponibilidade do transporte e localização dos passageiros antes de iniciar uma viagem
- Verificação de capacidade máxima do transporte
- Cálculo automático de rotas com conexões entre cidades usando busca em largura (BFS)
- Viagens encadeadas: quando não há trajeto direto, o sistema cria conexões automáticas
- Passageiros e transporte só chegam ao destino final quando todas as conexões são concluídas
- Simulação de viagens com avanço de horas
- Relatório de localização de passageiros e transportes
- Relatório de viagens em andamento com km percorridos
- Relatório de cidades mais visitadas
- Persistência de dados em arquivos de texto.

---

## Tipos de Trajeto e Transporte

O sistema suporta dois tipos: **Terrestre (T)** e **Aquático (A)**. Um transporte só pode utilizar trajetos do mesmo tipo.

---

## Exemplo de Uso

1. Cadastre as cidades de origem e destino
2. Cadastre os trajetos entre as cidades com tipo e distância
3. Cadastre um transporte na cidade de origem
4. Cadastre os passageiros na cidade de origem
5. Inicie a viagem escolhendo transporte, passageiros, origem e destino
6. Avance horas para simular o deslocamento
7. Consulte os relatórios para acompanhar o estado do sistema

