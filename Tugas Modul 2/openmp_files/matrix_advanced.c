#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

void multiply_advanced(int N, double *A, double *B, double *C, int BLOCK_SIZE) {
    // 1. Transpose Matriks B terlebih dahulu untuk akses memori baris-demi-baris (Stride-1)
    double *B_T = malloc(N * N * sizeof(double));
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            B_T[j * N + i] = B[i * N + j];
        }
    }

    // 2. Perkalian Matriks dengan Tiling/Blocking + Menggunakan data B yang sudah di-transpose
    #pragma omp parallel for collapse(2)
    for (int sj = 0; sj < N; sj += BLOCK_SIZE) {
        for (int si = 0; si < N; si += BLOCK_SIZE) {
            for (int sk = 0; sk < N; sk += BLOCK_SIZE) {

                // Blok Inti Perkalian Matriks
                for (int i = si; i < si + BLOCK_SIZE && i < N; i++) {
                    for (int j = sj; j < sj + BLOCK_SIZE && j < N; j++) {
                        double sum = 0;
                        for (int k = sk; k < sk + BLOCK_SIZE && k < N; k++) {
                            sum += A[i * N + k] * B_T[j * N + k]; // Mengakses B_T secara kontigu
                        }
                        C[i * N + j] += sum;
                    }
                }

            }
        }
    }
    free(B_T);
}

int main(int argc, char *argv[]) {
    int N = (argc > 1) ? atoi(argv[1]) : 512;
    int BLOCK_SIZE = 64; // Menyesuaikan dengan batasan L1/L2 Cache locality

    omp_set_num_threads(4); // Menggunakan ketetapan standar 4 thread

    double *A = calloc(N * N, sizeof(double));
    double *B = calloc(N * N, sizeof(double));
    double *C = calloc(N * N, sizeof(double));

    for (int i = 0; i < N*N; i++) {
        A[i] = 1.0; B[i] = 2.0;
    }

    double start = omp_get_wtime();
    multiply_advanced(N, A, B, C, BLOCK_SIZE);
    double end = omp_get_wtime();

    printf("ADVANCED_TIME=%.4f\n", end - start);

    free(A); free(B); free(C);
    return 0;
}
