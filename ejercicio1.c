#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

int main(void) {
    int creados = 0;
    setbuf(stdout, NULL);
    printf("Padre: PID = %ld\n", (long)getpid());

    for (int i = 1; i <= 3; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("Error al crear el hijo");
            break;
        }

        if (pid == 0) {
            srand((unsigned)time(NULL) ^ (unsigned)getpid());
            int segundos = 1 + rand() % 3;

            printf("Hijo %d: PID = %ld, PPID = %ld, espera = %d s\n",
                   i, (long)getpid(), (long)getppid(), segundos);

            sleep(segundos);
            _exit(i * 10);
        }

        creados++;
    }

    for (int orden = 1; orden <= creados; orden++) {
        int estado;
        pid_t terminado = wait(&estado);

        if (terminado < 0) {
            perror("Error al esperar al hijo");
            return 1;
        }

        if (WIFEXITED(estado)) {
            printf("Fin %d: PID = %ld, codigo = %d\n",
                   orden, (long)terminado, WEXITSTATUS(estado));
        }
    }

    return creados == 3 ? 0 : 1;
}
