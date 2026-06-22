#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main(int argc, char* argv[]) {
    int N = 1024;
    char *sched = (argc > 1) ? argv[1] : "static";
    int chunk   = (argc > 2) ? atoi(argv[2]) : 64;

    // Alokasi memori dinamis di Heap (Aman untuk Windows)
    double *A = (double *)malloc(N * N * sizeof(double));
    double *B = (double *)malloc(N * N * sizeof(double));
    double *C = (double *)malloc(N * N * sizeof(double));

    if (A == NULL || B == NULL || C == NULL) {
        printf("Alokasi memori gagal!\n");
        return 1;
    }

    srand(42);
    for (int i = 0; i < N * N; i++) {
        A[i] = (double)rand() / RAND_MAX;
        B[i] = (double)rand() / RAND_MAX;
    }

    omp_set_num_threads(4);

    // Pengaturan Environment Variable yang kompatibel untuk Windows & Linux
    char env_str[64];
    snprintf(env_str, 64, "%s,%d", sched, chunk);
    #ifdef _WIN32
        _putenv_s("OMP_SCHEDULE", env_str);
    #else
        setenv("OMP_SCHEDULE", env_str, 1);
    #endif

    double start = omp_get_wtime();

    #pragma omp parallel for schedule(runtime) collapse(2)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            double sum = 0;
            for (int k = 0; k < N; k++) {
                sum += A[i * N + k] * B[k * N + j];
            }
            C[i * N + j] = sum;
        }
    }
    double end = omp_get_wtime();

    printf("SCHED=%s CHUNK=%d TIME=%.4f\n", sched, chunk, end - start);

    free(A); free(B); free(C);
    return 0;
}
