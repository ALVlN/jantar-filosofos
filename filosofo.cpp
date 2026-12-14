#include <iostream>
#include <string>
#include <thread>       // apenas para sleep_for
#include <chrono>
#include <random>
#include <algorithm>    // std::min e std::max
#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <semaphore.h>

// Função para imprimir mensagens
void imprimir(const std::string& mensagem) {
    std::cout << mensagem + "\n" << std::flush;
}

// Abre um semáforo já criado pelo programa principal
sem_t* abrir_hashi(const std::string& base, int numero) {
    sem_t* sem = sem_open((base + std::to_string(numero)).c_str(), 0);
    if (sem == SEM_FAILED) {
        perror("sem_open");
        std::exit(1);
    }
    return sem;
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Este programa deve ser iniciado pelo jantar_dos_filosofos"
                  << std::endl;
        return 1;
    }

    // Dados recebidos do programa principal
    std::string base = argv[1];
    int meuNumero = std::atoi(argv[2]);
    int quantidade = std::atoi(argv[3]);

    int hashi_esquerda = meuNumero;
    int hashi_direita = (meuNumero + 1) % quantidade;

    // Hierarquia de recursos (evita deadlock)
    int primeiro = std::min(hashi_esquerda, hashi_direita);
    int segundo = std::max(hashi_esquerda, hashi_direita);

    sem_t* sem_primeiro = abrir_hashi(base, primeiro);
    sem_t* sem_segundo = abrir_hashi(base, segundo);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 9);

    std::string prefixo = "[" + std::to_string(meuNumero) + "] ";

    while (true) {
        auto t1 = 0; // TESTE: troque por dist(gen) depois
        imprimir(prefixo + "pensando por " + std::to_string(t1) + " segundos");
        std::this_thread::sleep_for(std::chrono::seconds(t1));

        imprimir(prefixo + "está com fome");

        imprimir(prefixo + "Vai pegar hashi " + std::to_string(primeiro));
        sem_wait(sem_primeiro);
        imprimir(prefixo + "Pegou hashi " + std::to_string(primeiro));

        std::this_thread::sleep_for(std::chrono::seconds(2)); // TESTE

        imprimir(prefixo + "Vai pegar hashi " + std::to_string(segundo));
        sem_wait(sem_segundo);
        imprimir(prefixo + "Pegou hashi " + std::to_string(segundo));

        auto t2 = dist(gen);
        imprimir(prefixo + "comendo por " + std::to_string(t2) + " segundos");
        std::this_thread::sleep_for(std::chrono::seconds(t2));

        sem_post(sem_primeiro);
        imprimir(prefixo + "Liberou hashi " + std::to_string(primeiro));
        sem_post(sem_segundo);
        imprimir(prefixo + "Liberou hashi " + std::to_string(segundo));
    }
}