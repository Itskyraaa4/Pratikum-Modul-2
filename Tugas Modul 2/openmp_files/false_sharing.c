#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 1000000
#define CACHE_LINE_SIZE 64 // Sesuai rata-rata arsitektur modern
#define NUM_THREADS 4

int array_fs[NUM_THREADS];

typedef struct {
    int value;
    char pad[CACHE_LINE_SIZE - sizeof(int)];
} PaddedInt;
PaddedInt array_pad[NUM_THREADS];

int array_priv[NUM_THREADS];

double run_false_sharing() {
    double start = omp_get_wtime();
    #pragma omp parallel num_threads(NUM_THREADS)
    {
        int id = omp_get_thread_num();
        for (int i = 0; i < N; i++) {
            array_fs[id]++;
        }
    }
    return omp_get_wtime() - start;
}

double run_padding() {
    double start = omp_get_wtime();
    #pragma omp parallel num_threads(NUM_THREADS)
    {
        int id = omp_get_thread_num();
        for (int i = 0; i < N; i++) {
            array_pad[id].value++;
        }
    }
    return omp_get_wtime() - start;
}

double run_private_var() {
    double start = omp_get_wtime();
    #pragma omp parallel num_threads(NUM_THREADS)
    {
        int local_val = 0;
        int id = omp_get_thread_num();
        for (int i = 0; i < N; i++) {
            local_val++;
        }
        array_priv[id] = local_val;
    }
    return omp_get_wtime() - start;
}

int main() {
    printf("FS=%.6f\n", run_false_sharing());
    printf("PAD=%.6f\n", run_padding());
    printf("PRIV=%.6f\n", run_private_var());
    return 0;
}
