#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <stdlib.h>

int cadeirasLivres = 5;
int expedienteEncerrado = 0;

pthread_mutex_t mutexCadeiras;
sem_t semClientes;
sem_t semBarbeiro;


void *threadCliente(void *arg) {
    int idCliente = *(int *)arg;

    printf("Cliente %d chegou na barbearia \n", idCliente);

    pthread_mutex_lock(&mutexCadeiras);

    if (cadeirasLivres > 0) {
        cadeirasLivres--;
        pthread_mutex_unlock(&mutexCadeiras);
        printf("Cliente %d sentou na espera, cadeiras livres: %d\n\n", idCliente, cadeirasLivres);

        sem_post(&semClientes);

        sem_wait(&semBarbeiro);
        printf("Cliente %d está cortando o cabelo!\n\n", idCliente);
    } else {
        printf("Barbearia lotada, cliente %d foi embora frustrado!\n\n", idCliente);
        pthread_mutex_unlock(&mutexCadeiras);
    }
    return NULL;
}

void *threadBarbeiro(void *arg) {
    printf("Barbeiro chegou para trabalhar. Indo dormir até aparecer alguém\n\n");

    while(1){
        sem_wait(&semClientes);

        if (expedienteEncerrado) {
            printf("Expediente encerrado! Barbeiro indo para casa.\n");
            break;
        }

        pthread_mutex_lock(&mutexCadeiras);
        cadeirasLivres++;
        printf("O barbeiro chamou um cliente, cadeiras livres agora: %d\n", cadeirasLivres);

        pthread_mutex_unlock(&mutexCadeiras);
        sem_post(&semBarbeiro);

        sleep(2);
        printf("Barbeiro terminou o corte!\n\n");
    }
    return NULL;
}

int main() {
    printf("Abrindo a barbearia...\n");

    pthread_mutex_init(&mutexCadeiras, NULL);
    sem_init(&semClientes, 0, 0);
    sem_init(&semBarbeiro, 0, 0);

    pthread_t clientes[7];
    pthread_t barbeiro;

    int ids[7];
    pthread_create(&barbeiro, NULL, threadBarbeiro, NULL);

    for (int i = 0; i < 7; i++) {
        ids[i] = i + 1;
        pthread_create(&clientes[i], NULL, threadCliente, &ids[i]);

        usleep(50000);
    }

    for (int i = 0; i < 7; i++) {
        pthread_join(clientes[i], NULL);
    }

    expedienteEncerrado = 1;
    sem_post(&semClientes);

    pthread_join(barbeiro, NULL);

    pthread_mutex_destroy(&mutexCadeiras);
    sem_destroy(&semBarbeiro);
    sem_destroy(&semClientes);
    return 0;
}