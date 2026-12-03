#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
    int ida[2], vuelta[2];
    int numeros[10];
    double promedio;

    // El padre lee los 10 números antes de crear al hijo.
    printf("Escribe 10 numeros enteros separados por espacios:\n");
    for (int i = 0; i < 10; i++) {
        if (scanf("%d", &numeros[i]) != 1) {
            fprintf(stderr, "Debes ingresar 10 numeros enteros.\n");
            return 1;
        }
    }

    if (pipe(ida) == -1 || pipe(vuelta) == -1) {
        perror("Error al crear las tuberias");
        return 1;
    }

    pid_t hijo = fork();
    if (hijo == -1) {
        perror("Error al crear el hijo");
        return 1;
    }

    if (hijo == 0) {
        // HIJO: lee de ida y escribe en vuelta.
        close(ida[1]);
        close(vuelta[0]);

        int recibidos[10];
        if (read(ida[0], recibidos, sizeof recibidos) != sizeof recibidos) {
            _exit(1);
        }
        close(ida[0]);

        long long suma = 0;
        for (int i = 0; i < 10; i++) {
            suma += recibidos[i];
        }
        promedio = suma / 10.0;

        if (write(vuelta[1], &promedio, sizeof promedio) != sizeof promedio) {
            _exit(1);
        }
        close(vuelta[1]);
        _exit(0);
    }

    // PADRE: escribe en ida y lee de vuelta.
    close(ida[0]);
    close(vuelta[1]);

    if (write(ida[1], numeros, sizeof numeros) != sizeof numeros) {
        perror("Error al enviar los numeros");
        return 1;
    }
    close(ida[1]);

    ssize_t bytes = read(vuelta[0], &promedio, sizeof promedio);
    close(vuelta[0]);

    int estado;
    if (waitpid(hijo, &estado, 0) == -1) {
        perror("Error al esperar al hijo");
        return 1;
    }
    if (bytes != sizeof promedio || !WIFEXITED(estado) || WEXITSTATUS(estado) != 0) {
        fprintf(stderr, "El padre no recibio el promedio completo.\n");
        return 1;
    }

    printf("Padre: envie 10 enteros al hijo PID %ld.\n", (long)hijo);
    printf("Padre: promedio recibido del hijo = %.2f\n", promedio);
    return 0;
}
