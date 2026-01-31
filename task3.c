#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/wait.h>

// 1. Zmienna globalna i mutex
int balance = 1000;
pthread_mutex_t mutex;

// Funkcja wątku
void* worker(void* arg) {
    for (int i = 0; i < 50; i++) {
        // 3. Sekcja krytyczna
        pthread_mutex_lock(&mutex);
        balance -= 10;
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    pthread_t threads[3];

    // Inicjalizacja mutexa
    pthread_mutex_init(&mutex, NULL);

    // 2. Utworzenie 3 wątków
    for (int i = 0; i < 3; i++) {
        pthread_create(&threads[i], NULL, worker, NULL);
    }

    // 4. Czekanie na wątki
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("[Rodzic] Wszystkie watki zakonczone.\n");

    // Usunięcie mutexa
    pthread_mutex_destroy(&mutex);

    // 5. fork() po join
    pid_t pid = fork();

    if (pid == 0) {
        // 6. Proces potomny
        if (balance == -500) {
            printf("[Potomek] Stan konta:%d. Bilans zgodny\n", balance);
        } else {
            printf("[Potomek] Stan konta:%d. Blad synchronizacji\n", balance);
        }
    }

    return 0;
}

