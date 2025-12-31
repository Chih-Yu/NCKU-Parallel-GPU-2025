#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <omp.h>

void multi_matrix_vector(float* a, float* b, float* result, int size);
void multi_vector_const(float* a, float n, float* result, int size);
void add_vector(float* a, float* b, float* result, int size);
void sub_vector(float* a, float* b, float* result, int size);
void multi_trans(float* transA, float* A, float* result, int size);
void CG_method(float* A, float* b, float* x, int size);
void readMatrixFromFile(const char* filename, float* matrix, int gridsize);

float RTR = 0;
float PTAP = 0;
float RTR2 = 0;

int main() {
    int domain = 1;
    float interval = 0.01;
    int N = domain / interval;
    int gridsize = N * N;

    float* A = calloc(gridsize * gridsize, sizeof(float));
    float* b = calloc(gridsize, sizeof(float));
    float* x = calloc(gridsize, sizeof(float));
    for (int i = 0; i < gridsize; i++) x[i] = 1.0f;

    readMatrixFromFile("matrixA.txt", A, gridsize * gridsize);
    readMatrixFromFile("matrixB.txt", b, gridsize);

    omp_set_num_threads(8);

    double start = omp_get_wtime();

    CG_method(A, b, x, gridsize);

    FILE *file = fopen("result.txt", "w");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            fprintf(file, "%10f ", x[i * N + j]);  // 將矩陣寫入檔案
        }
        fprintf(file, "\n");  // 每列矩陣換行
    }

    double end = omp_get_wtime();
    printf("\ntime: %lf\n", end - start);
    
    return 0;
}


void multi_matrix_vector(float* a, float* b, float* result, int size) {
    #pragma omp for
    for(int i=0; i<size; i++) result[i]=0;
    #pragma omp for
    for(int i = 0; i < size; i++) {
        for(int j = 0; j < size; j++) {
            result[i] += a[i * size + j] * b[j]; 
        }
    }
}

void multi_vector_const(float* a, float n, float* result, int size) {
    #pragma omp for
    for(int i = 0; i < size; i++) {
        result[i] = a[i] * n;
    }
}

void add_vector(float* a, float* b, float* result, int size) {
    #pragma omp for
    for(int i = 0; i < size; i++) {
        result[i] = a[i] + b[i];
    }
}

void sub_vector(float* a, float* b, float* result, int size) {
    #pragma omp for
    for(int i = 0; i < size; i++) {
        result[i] = a[i] - b[i];
    }
}

void multi_trans_rtr(float* transA, float* A, int size){
   #pragma omp for reduction(+:RTR)
    for(int i = 0; i < size; i++) {
        RTR += transA[i] * A[i];
    }
}

void multi_trans_ptat(float* transA, float* A, int size){
   #pragma omp for reduction(+:PTAP)
    for(int i = 0; i < size; i++) {
        PTAP += transA[i] * A[i];
    }
}

void multi_trans_rtr2(float* transA, float* A, int size){
   #pragma omp for reduction(+:RTR2)
    for(int i = 0; i < size; i++) {
        RTR2 += transA[i] * A[i];
    }
}


void CG_method(float* A, float* b, float* X, int size) {
    int iter = 200;

    float *AX = (float*)malloc(size * sizeof(float));
    float *R = (float*)malloc(size * sizeof(float));
    float *P = (float*)malloc(size * sizeof(float));
    float *AP = (float*)malloc(size * sizeof(float));
    float alpha = 0;
    float beta = 0;

    #pragma omp parallel
    {
        multi_matrix_vector(A, X, AX, size);

        for(int i = 0; i < size; i++) {
            R[i] = b[i] - AX[i];
            P[i] = R[i];
        }

        for(int i = 0; i < iter; i++) {
            multi_matrix_vector(A, P, AP, size);        
            multi_trans_rtr(R, R, size);
            multi_trans_ptat(P, AP, size);
            alpha = RTR / PTAP;

            #pragma omp for
            for (int i=0; i<size; i++){
                float tempX = X[i] + alpha * P[i];
                float tempR = R[i] - alpha * AP[i];

                X[i] = tempX;
                R[i] = tempR;
            }

            multi_trans_rtr2(R, R, size);
            beta = RTR2 / RTR;

            float *betaP = (float*)malloc(size * sizeof(float));
            multi_vector_const(P, beta, betaP, size);
            add_vector(R, betaP, P, size);

            RTR = 0;
            PTAP = 0;
            RTR2 = 0;
        }
    }
}

void readMatrixFromFile(const char* filename, float* matrix, int gridsize) {
    FILE* file = fopen(filename, "r");  // 以讀取模式開啟文件
    if (file == NULL) {
        printf("無法開啟檔案 %s\n", filename);
        exit(1);
    }

    for (int i = 0; i < gridsize; i++) {
        if (fscanf(file, "%f", &matrix[i]) != 1) {  // 讀取一個浮點數，存入 matrix[i]
            printf("讀取數據時發生錯誤。\n");
            break;
        }
    }

    fclose(file);  // 關閉文件
}
