#include <iostream>
#include <thread>
#include <semaphore>
#include <vector>
#include <array>
#include <random>
#include <chrono>

constexpr int QUANTIDADE_DE_FILOSOFOS = 5;

// Função para imprimir mensagens
void imprimir(const std::string& mensagem) {
    std::cout << mensagem << std::endl;
}

// Array de semáforos binários (C++20) inicializados com valor 1
std::array<std::binary_semaphore, QUANTIDADE_DE_FILOSOFOS> hashis{
    std::binary_semaphore{1},
    std::binary_semaphore{1},
    std::binary_semaphore{1},
    std::binary_semaphore{1},
    std::binary_semaphore{1}
};

// Realiza operação de espera (acquire / P)
void esperar(int semaforo) {
    hashis[semaforo].acquire();
}

// Realiza operação de sinalização (release / V)
void sinalizar(int semaforo) {
    hashis[semaforo].release();
}

// Função para modelar o comportamento dos filósofos
void filosofo(int meuNumero) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 9);

    int hashi_esquerda = meuNumero;
    int hashi_direita = (meuNumero + 1) % QUANTIDADE_DE_FILOSOFOS;

    std::string prefixo = "[" + std::to_string(meuNumero) + "] ";

    while (true) {
        // Pensar
        auto t1 = 0; // TESTE: todos ficam com fome juntos
        imprimir(prefixo + "pensando por " + std::to_string(t1) + " segundos");
        std::this_thread::sleep_for(std::chrono::seconds(t1));

        imprimir(prefixo + "está com fome");

        // Pegar hashi da esquerda
        imprimir(prefixo + "Vai pegar hashi " + std::to_string(hashi_esquerda));
        esperar(hashi_esquerda);
        imprimir(prefixo + "Pegou hashi " + std::to_string(hashi_esquerda));

        // TESTE: pausa para forçar o cenário de deadlock
        std::this_thread::sleep_for(std::chrono::seconds(2));

        // Pegar hashi da direita
        imprimir(prefixo + "Vai pegar hashi " + std::to_string(hashi_direita));
        esperar(hashi_direita);
        imprimir(prefixo + "Pegou hashi " + std::to_string(hashi_direita));

        // Comer
        auto t2 = dist(gen);
        imprimir(prefixo + "comendo por " + std::to_string(t2) + " segundos");
        std::this_thread::sleep_for(std::chrono::seconds(t2));

        // Liberar hashi da esquerda
        imprimir(prefixo + "Vai liberar hashi " + std::to_string(hashi_esquerda));
        sinalizar(hashi_esquerda);
        imprimir(prefixo + "Liberou hashi " + std::to_string(hashi_esquerda));

        // Liberar hashi da direita
        imprimir(prefixo + "Vai liberar hashi " + std::to_string(hashi_direita));
        sinalizar(hashi_direita);
        imprimir(prefixo + "Liberou hashi " + std::to_string(hashi_direita));
    }
}

int main() {
    std::vector<std::thread> filosofos;

    for (int i = 0; i < QUANTIDADE_DE_FILOSOFOS; ++i) {
        filosofos.emplace_back(filosofo, i);
    }

    for (auto& t : filosofos) {
        if (t.joinable()) {
            t.join();
        }
    }
    return 0;
}