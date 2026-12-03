#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    for (int i = 1; i <= 4; i++) {
        pid_t hijo = fork();

        if (hijo < 0) {
            perror("fork");
            return 1;
        }

        if (hijo == 0) {
            switch (i) {
                case 1:
                    puts("proceso 1");
                    fflush(stdout);
                    _exit(0);
                case 2:
                    execlp("ls", "ls", "-l", (char *)NULL);
                    break;
                case 3:
                    execlp("touch", "touch", "texto.txt", (char *)NULL);
                    break;
                case 4:
                    execlp("cat", "cat", "ejercicio5.c", (char *)NULL);
                    break;
            }

            perror("execlp");
            _exit(1);
        }

        // El padre espera a cada hijo para mostrar las salidas en orden.
        int estado;
        if (waitpid(hijo, &estado, 0) < 0) {
            perror("waitpid");
            return 1;
        }
        if (!WIFEXITED(estado) || WEXITSTATUS(estado) != 0) {
            fprintf(stderr, "El hijo %d termino con un error.\n", i);
            return 1;
        }
    }

    return 0;
}
