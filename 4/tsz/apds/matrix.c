#include <stdio.h>
#include <omp.h>


int main(){
    int threads;

    printf("Processzorok szama: %d\n", omp_get_num_procs());
    printf("Alapertelmezett szalak szama: %d\n", omp_get_max_threads());

    printf("Add meg a szalak szamat (1-%d): ", omp_get_max_threads());
    if (scanf("%d", &threads) != 1 || threads < 1 || threads > omp_get_max_threads()) {
        printf("Hibas bemenet.\n");
        return 1;
    }
    omp_set_num_threads(threads);

    unsigned int N, M;

    printf("N = ");
    if(scanf("%u", &N) != 1) {
        printf("Hibas bemenet!\n");
        return 1;
    }
    printf("M = ");
    if(scanf("%u", &M) != 1) {
        printf("Hibas bemenet!\n");
        return 1;
    }

    if(N < 2 || M < 2) {
        printf("N es M legalabb 2 legyen!\n");
        return 1;
    }

    int A[N][M];
    int B[N-1][M-1];
    int C[N-1][M-1];
    int Bp[N-1][M-1];
    int Cp[N-1][M-1];
    double average = 0.0, averageP = 0.0;
    int aboveAverage = 0, aboveAverageP = 0;

    for(int i = 0; i < N; i++){
        for(int j = 0; j < M; j++){
            if(scanf("%d", &A[i][j]) != 1 || A[i][j] >= 1001 || A[i][j] <= -1001) {
                printf("Hibas bemenet!\n");
                return 1;
            }
        }
    }

    double startS = omp_get_wtime();

    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < M - 1; j++) {
            B[i][j] = A[i][j] + A[i][j + 1] + A[i + 1][j] + A[i + 1][j + 1];
        }
    }

    for(int i = 0; i < N - 1; i++){
        for(int j = 0; j < M - 1; j++){
            average += B[i][j];
        }
    }

    average = average / ((N - 1) * (M - 1));

    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < M - 1; j++) {
            C[i][j] = (B[i][j] > average) ? 1 : 0;
            if(C[i][j] == 1) {
                aboveAverage++;
            }
        }
    }

    double timeS = omp_get_wtime() - startS;

    double startP = omp_get_wtime();

    #pragma omp parallel for collapse(2)
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < M - 1; j++) {
            Bp[i][j] = A[i][j] + A[i][j + 1] + A[i + 1][j] + A[i + 1][j + 1];
        }
    }

    #pragma omp parallel for collapse(2) reduction(+:averageP)
    for(int i = 0; i < N - 1; i++){
        for(int j = 0; j < M - 1; j++){
            averageP += Bp[i][j];
        }
    }

    averageP = averageP / ((N - 1) * (M - 1));

    #pragma omp parallel for collapse(2) reduction(+:aboveAverageP)
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < M - 1; j++) {
            Cp[i][j] = (Bp[i][j] > averageP) ? 1 : 0;
            if(Cp[i][j] == 1) {
                aboveAverageP++;
            }
        }
    }

    double timeP = omp_get_wtime() - startP;

    printf("A matrix:\n");
    for(int i = 0; i < N; i++){
        for(int j = 0; j < M; j++){
            printf("%d ", A[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    printf("B matrix (szekvencialis):\n");
    for(int i = 0; i < N - 1; i++){
        for(int j = 0; j < M - 1; j++){
            printf("%d ", B[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    printf("Atlag: %.2f\n", average);

    printf("\n");
    printf("C matrix (szekvencialis):\n");
    for(int i = 0; i < N - 1; i++){
        for(int j = 0; j < M - 1; j++){
            printf("%d ", C[i][j]);
        }
        printf("\n");
    }

    printf("\n");
    printf("Atlag feletti blokkok szama: %d\n", aboveAverage);

    printf("\n");
    printf("B matrix (parhuzamos):\n");
    for(int i = 0; i < N - 1; i++){
        for(int j = 0; j < M - 1; j++){
            printf("%d ", Bp[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    printf("Atlag (parhuzamos): %.2f\n", averageP);

    printf("\n");
    printf("C matrix (parhuzamos):\n");
    for(int i = 0; i < N - 1; i++){
        for(int j = 0; j < M - 1; j++){
            printf("%d ", Cp[i][j]);
        }
        printf("\n");
    }

    printf("\n");
    printf("Atlag feletti blokkok szama (parhuzamos): %d\n", aboveAverageP);

    printf("\n");
    printf("Szekvencialis ido: %f mp\n", timeS);
    printf("Parhuzamos ido (%d szal): %f mp\n", threads, timeP);

    return 0;
}