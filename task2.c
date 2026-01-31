#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid;
    int status;

    // 1. Utworzenie procesu potomnego
    pid = fork();

    if (pid < 0) {
        // błąd fork()
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        // ===== PROCES WORKER =====
        pid_t mypid = getpid();

        if (mypid % 3 == 0) {
            exit(0); // sukces
        } else {
            exit(1); // błąd
        }
    } else {
        // ===== PROCES WATCHDOG =====
        wait(&status);

        if (WIFEXITED(status)) {
            int code = WEXITSTATUS(status);

            if (code == 0) {
                printf("Proces %d zakonczony poprawnie\n", pid);
            } else {
                printf("Awaria procesu %d. Restart...\n", pid);
            }
        }
    }

    return 0;
}
