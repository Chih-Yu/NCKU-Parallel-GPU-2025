#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 1000
#define T 1000000
#define PHI 0.1

float L, R;

void Init(float* a, float* b) {

    for(int i = 0; i < N; i++) {
        if(i < 0.5 * N) {
            a[i] = 0;
        } else {
            a[i] = 1;
        }
    }
}

void Calc(float *a, float*b) {

        #pragma omp for
        for(int i = 0; i < N; i++) {
            float L = 0;
            float R = 0;
            if(i == 0) {
                L = a[i];
            } else {
                L = a[i-1];
            }

            if(i == N - 1) {
                R = a[i];
            } else {
                R = a[i+1];
            }

            b[i] = a[i] + PHI * (L + R - 2 * a[i]);
        }
        // #pragma omp barrier

        #pragma omp for
        for(int i = 0; i < N;i++) {
            a[i] = b[i];
        }
        // #pragma omp barrier


}


void Save(float* a) {
    FILE *file = fopen("tutorial_3b.txt", "w");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }
    for (int i = 0; i < N; i++) {
        fprintf(file, "%f\n", a[i]);
    }
    fclose(file);
}

int main() {
    float* a = (float*)malloc(N * sizeof(float));
    float* b = (float*)malloc(N * sizeof(float));

    omp_set_num_threads(8);

    Init(a,b);

    
    double start_time = omp_get_wtime(); // 開始計時

    #pragma omp parallel
    {
        // int tid = omp_get_thread_num();
        for(int j = 0; j < T; j++) {
            // printf("Thread %d in step %d\n", tid, j);
            Calc(a, b);
            // #pragma omp barrier
        }
    }

    double end_time = omp_get_wtime(); // 結束計時
    printf("Total execution time: %f seconds\n", end_time - start_time);

    Save(a);
    free(a); free(b);
    return 0;
}