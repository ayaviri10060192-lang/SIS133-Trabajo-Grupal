#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>

#define AUTOS 8
#define PLAZAS 3

sem_t plazas;
pthread_barrier_t inicio;

void *estacionar(void *argumento) {
    int id = *(int *)argumento;

    // Los ocho autos esperan aquí para intentar entrar al mismo tiempo.
    pthread_barrier_wait(&inicio);

    while (sem_wait(&plazas) == -1) {
        if (errno != EINTR) {
            perror("sem_wait");
            return NULL;
        }
    }

    printf("Auto %d estacionado\n", id);
    sleep(2);
    printf("Auto %d saliendo\n", id);

    sem_post(&plazas);
    return NULL;
}

int main(void) {
    pthread_t autos[AUTOS];
    int ids[AUTOS];

    if (sem_init(&plazas, 0, PLAZAS) == -1) {
        perror("sem_init");
        return 1;
    }

    if (pthread_barrier_init(&inicio, NULL, AUTOS) != 0) {
        fprintf(stderr, "Error al crear la barrera de inicio\n");
        return 1;
    }

    for (int i = 0; i < AUTOS; i++) {
        ids[i] = i + 1;
        if (pthread_create(&autos[i], NULL, estacionar, &ids[i]) != 0) {
            fprintf(stderr, "Error al crear el auto %d\n", ids[i]);
            return 1;
        }
    }

    for (int i = 0; i < AUTOS; i++) {
        pthread_join(autos[i], NULL);
    }

    pthread_barrier_destroy(&inicio);
    sem_destroy(&plazas);
    return 0;
}
