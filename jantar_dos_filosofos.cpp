#include <iostream>
#include <string>
#include <vector>
#include <cstdio>       // perror
#include <cstdlib>      // atoi
#include <csignal>      // sinais (Ctrl+C)
#include <fcntl.h>      // O_CREAT, O_EXCL
#include <semaphore.h>  // semáforos POSIX
#include <sys/wait.h>   // waitpid
#include <unistd.h>     // fork, execve

extern char** environ;

int main(int argc, char* argv[]) {
    if (argc != 3 || std::atoi(argv[2]) < 2) {
        std::cerr << "Uso: " << argv[0]
                  << " [NOME_PROGRAMA] [NUMERO_FILOSOFOS >= 2]" << std::endl;
        return 1;
    }

    char* programa = argv[1];
    int quantidade = std::atoi(argv[2]);
    std::string base = "/hashi_";

    // Bloqueia os sinais para o pai tratá-los com sigwait
    sigset_t sinais, mascara_original;
    sigemptyset(&sinais);
    sigaddset(&sinais, SIGINT);   // Ctrl+C
    sigaddset(&sinais, SIGTERM);  // encerramento (ex.: timeout)
    sigaddset(&sinais, SIGCHLD);  // um filho terminou
    sigprocmask(SIG_BLOCK, &sinais, &mascara_original);

    // Cria um semáforo nomeado (valor 1) para cada hashi
    for (int i = 0; i < quantidade; ++i) {
        std::string nome = base + std::to_string(i);
        sem_unlink(nome.c_str()); // remove sobras de execuções anteriores
        sem_t* sem = sem_open(nome.c_str(), O_CREAT | O_EXCL, 0600, 1);
        if (sem == SEM_FAILED) {
            perror("sem_open");
            return 1;
        }
        sem_close(sem); // o pai não usa o semáforo
    }

    // Cria um processo para cada filósofo
    std::vector<pid_t> filhos;
    for (int i = 0; i < quantidade; ++i) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            break;
        }
        if (pid == 0) { // código do filho
            sigprocmask(SIG_SETMASK, &mascara_original, nullptr);

            std::string numero = std::to_string(i);
            std::string total = std::to_string(quantidade);
            char* args[] = {programa, base.data(), numero.data(),
                            total.data(), nullptr};

            execve(programa, args, environ);
            perror("execve"); // só chega aqui se o execve falhar
            _exit(1);
        }
        filhos.push_back(pid);
    }

    // Espera Ctrl+C ou o término de algum filho
    if (static_cast<int>(filhos.size()) == quantidade) {
        int sinal;
        sigwait(&sinais, &sinal);
    }

    // Limpeza: encerra os filhos e remove os semáforos
    for (pid_t pid : filhos) kill(pid, SIGTERM);
    for (pid_t pid : filhos) waitpid(pid, nullptr, 0);
    for (int i = 0; i < quantidade; ++i) {
        sem_unlink((base + std::to_string(i)).c_str());
    }

    std::cout << "\nJantar encerrado, semáforos removidos." << std::endl;
    return 0;
}