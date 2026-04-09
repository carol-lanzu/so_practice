// Escreva um programa em C onde a thread principal cria outras 128 threads. Deve existir um contador global iniciado em 0. Cada uma das 128 threads deve incrementar o contador 1000 vezes. A thread principal deve aguardar as demais threads terminarem e então imprimir o valor final do contador.

// Claramente, existe uma condição de corrida. Elimine-a utilizando um mutex.

// Você deve utilizar a biblioteca pthreads.

#include <iostream>
#include <pthread.h>
// using namespace std;
pthread_mutex_t my_mutex;
int counter = 0;

void* counter_fuction(void* arg){
    for(int i=0; i<1000; i++){
        pthread_mutex_lock(&my_mutex);
        counter ++;
        pthread_mutex_unlock(&my_mutex);
    }
    return NULL;
}

int main (){
    pthread_mutex_init(&my_mutex, NULL);
    pthread_t threads[128];
    for (int i=0; i<128; i++){
        pthread_create(&threads[i], NULL, counter_fuction, NULL);
    }
    for (int i = 0; i < 128; i++) {
        pthread_join(threads[i], NULL);
    }
    std::cout << counter<< std::endl;
    pthread_mutex_destroy(&my_mutex);
    return 0;
}