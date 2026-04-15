#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    int fd[2];
    pipe(fd);

    pid_t filhos[10];
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        pid_t pid = fork();

        if (pid == 0) {
            close(fd[1]);
            pid_t sorteado;
            read(fd[0], &sorteado, sizeof(pid_t));

            if (sorteado == getpid()) {
                cout << getpid() << ": fui sorteado" << endl;
            }

            close(fd[0]);
            exit(0);
        } else {
            filhos[i] = pid;
        }
    }

    close(fd[0]);

    int indice = rand() % 10;
    pid_t vencedor = filhos[indice];

    cout << "PID sorteado: " << vencedor << endl;

    for (int i = 0; i < 10; i++) {
        write(fd[1], &vencedor, sizeof(pid_t));
    }

    close(fd[1]);

    for (int i = 0; i < 10; i++) {
        wait(NULL);
    }

    return 0;
}