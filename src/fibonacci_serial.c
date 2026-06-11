#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

double GetTime() {
    struct timeval t;
    gettimeofday(&t, NULL);
    return t.tv_sec + t.tv_usec / 1e6;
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

    long long *fib = malloc(n * sizeof(long long));
    if (!fib) {
        fprintf(stderr, "Error al asignar memoria\n");
        return 1;
    }

    double start = GetTime();

    if (n >= 1) fib[0] = 0;
    if (n >= 2) fib[1] = 1;
    for (int i = 2; i < n; i++) {
        fib[i] = fib[i-1] + fib[i-2];
    }

    double elapsed = GetTime() - start;

    printf("N = %d elementos calculados\n", n);
    printf("Tiempo: %.6f segundos\n", elapsed);
    printf("Primeros 10: ");
    for (int i = 0; i < 10 && i < n; i++) printf("%lld ", fib[i]);
    printf("\n");

    free(fib);
    return 0;
}
