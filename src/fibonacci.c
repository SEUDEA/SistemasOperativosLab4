#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    long long *arreglo;
    int n;
} ThreadArgs;

void *calcFibonacci(void *arg) {
    ThreadArgs *args = (ThreadArgs *) arg;
    long long *fib = args->arreglo;
    int n = args->n;

    if (n >= 1) fib[0] = 0;
    if (n >= 2) fib[1] = 1;

    for (int i = 2; i < n; i++) {
        fib[i] = fib[i-1] + fib[i-2];
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <N>\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    if (n <= 0) {
        fprintf(stderr, "N debe ser mayor que 0\n");
        return 1;
    }

    long long *arreglo = malloc(n * sizeof(long long));
    if (!arreglo) {
        fprintf(stderr, "Error al asignar memoria\n");
        return 1;
    }

    ThreadArgs args = { arreglo, n };

    pthread_t hilo;
    pthread_create(&hilo, NULL, calcFibonacci, &args);
    pthread_join(hilo, NULL);

    for (int i = 0; i < n; i++) {
        printf("%lld", arreglo[i]);
        if (i < n - 1) printf(" ");
    }
    printf("\n");

    free(arreglo);
    return 0;
}
