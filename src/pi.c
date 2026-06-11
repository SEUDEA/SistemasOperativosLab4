#include <stdio.h>
#include <stdlib.h>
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

double CalcPi(int n) {
    const double fH = 1.0 / (double) n;
    double fSum = 0.0;
    double fX;
    int i;

    for (i = 0; i < n; i++) {
        fX = fH * ((double)i + 0.5);
        fSum += f(fX);
    }
    return fH * fSum;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <n>\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    double start = GetTime();
    double pi = CalcPi(n);
    double elapsed = GetTime() - start;

    printf("π ≈ %.15f\n", pi);
    printf("Tiempo: %.6f segundos\n", elapsed);
    return 0;
}
