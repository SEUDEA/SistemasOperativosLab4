#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>
#include <math.h>

double GetTime() {
    struct timeval t;
    gettimeofday(&t, NULL);
    return t.tv_sec + t.tv_usec / 1e6;
}

double f(double x) {
    return 4.0 / (1.0 + x * x);
}

typedef struct {
    int inicio;
    int fin;
    double fH;
} ThreadArgs;

void *calcPiThread(void *arg) {
    ThreadArgs *args = (ThreadArgs *) arg;
    double fSum = 0.0;
    double fX;
    int i;

    for (i = args->inicio; i < args->fin; i++) {
        fX = args->fH * ((double)i + 0.5);
        fSum += f(fX);
    }

    /* Retornar suma parcial via pthread_join — se castea a void* */
    double *resultado = malloc(sizeof(double));
    *resultado = fSum;
    return (void *) resultado;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Uso: %s <n> <T>\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    int T = atoi(argv[2]);
    double fH = 1.0 / (double) n;

    pthread_t *hilos = malloc(T * sizeof(pthread_t));
    ThreadArgs *args = malloc(T * sizeof(ThreadArgs));

    int porHilo = n / T;
    int resto = n % T;

    double start = GetTime();

    int inicio = 0;
    for (int t = 0; t < T; t++) {
        args[t].fH = fH;
        args[t].inicio = inicio;
        args[t].fin = inicio + porHilo + (t < resto ? 1 : 0);
        inicio = args[t].fin;
        pthread_create(&hilos[t], NULL, calcPiThread, &args[t]);
    }

    double fSumTotal = 0.0;
    for (int t = 0; t < T; t++) {
        void *ret;
        pthread_join(hilos[t], &ret);
        double *parcial = (double *) ret;
        fSumTotal += *parcial;
        free(parcial);
    }

    double pi = fH * fSumTotal;
    double elapsed = GetTime() - start;

    printf("π ≈ %.15f\n", pi);
    printf("Tiempo: %.6f segundos\n", elapsed);

    free(hilos);
    free(args);
    return 0;
}
