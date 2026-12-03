#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define CANTIDAD 10000000
#define HILOS 4

static int numeros[CANTIDAD];
static int total_primos = 0;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

static int es_primo(int n) {
    if (n < 2) return 0;

    for (int divisor = 2; divisor * divisor <= n; divisor++) {
        if (n % divisor == 0) return 0;
    }
    return 1;
}

static void *contar_primos(void *argumento) {
    int id = *(int *)argumento;
    int inicio = id * (CANTIDAD / HILOS);
    int fin = inicio + CANTIDAD / HILOS;
    int local = 0;

    // Cada hilo cuenta los primos de su propia parte del arreglo.
    for (int i = inicio; i < fin; i++) {
        local += es_primo(numeros[i]);
    }

    // Solo un hilo a la vez puede actualizar el total global.
    pthread_mutex_lock(&mutex);
    total_primos += local;
    printf("Hilo %d: revisados = %d, primos = %d\n",
           id + 1, fin - inicio, local);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main(void) {
    pthread_t hilos[HILOS];
    int ids[HILOS];

    srand((unsigned)time(NULL) ^ (unsigned)getpid());
    for (int i = 0; i < CANTIDAD; i++) {
        numeros[i] = 1 + rand() % 10000;
    }

    for (int i = 0; i < HILOS; i++) {
        ids[i] = i;
        if (pthread_create(&hilos[i], NULL, contar_primos, &ids[i]) != 0) {
            fprintf(stderr, "Error al crear el hilo %d\n", i + 1);
            return 1;
        }
    }

    for (int i = 0; i < HILOS; i++) {
        if (pthread_join(hilos[i], NULL) != 0) return 1;
    }

    printf("Total de primos en %d numeros: %d\n", CANTIDAD, total_primos);
    pthread_mutex_destroy(&mutex);
    return 0;
}
