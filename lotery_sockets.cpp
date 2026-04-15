#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(12345);

    bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    listen(server_fd, 10);

    for (int i = 0; i < 10; i++) {
        if (fork() == 0) {
            int sock = socket(AF_INET, SOCK_STREAM, 0);
            struct sockaddr_in serv_addr;
            serv_addr.sin_family = AF_INET;
            serv_addr.sin_port = htons(12345);
            inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

            connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr));

            pid_t my_pid = getpid();
            send(sock, &my_pid, sizeof(my_pid), 0);

            pid_t winning_pid;
            recv(sock, &winning_pid, sizeof(winning_pid), 0);

            if (my_pid == winning_pid) {
                cout << my_pid << ": fui sorteado\n";
            }

            close(sock);
            exit(0);
        }
    }

    int client_sockets[10];
    pid_t pids[10];

    for (int i = 0; i < 10; i++) {
        client_sockets[i] = accept(server_fd, nullptr, nullptr);
        recv(client_sockets[i], &pids[i], sizeof(pid_t), 0);
    }

    srand(time(NULL));
    int winner_index = rand() % 10;
    pid_t winner_pid = pids[winner_index];

    cout << "PID sorteado: " << winner_pid << "\n";

    for (int i = 0; i < 10; i++) {
        send(client_sockets[i], &winner_pid, sizeof(winner_pid), 0);
        close(client_sockets[i]);
    }

    close(server_fd);

    for (int i = 0; i < 10; i++) {
        wait(NULL);
    }

    return 0;
}