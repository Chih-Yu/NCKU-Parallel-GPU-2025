#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>


void multi_matrix_vector(float* a, float* b, float* result, int size);
void multi_vector_const(float* a, float n, float* result, int size);
void add_vector(float* a, float* b, float* result, int size);
void sub_vector(float* a, float* b, float* result, int size);
void multi_trans(float* transA, float* A, float* result, int size);
void CG_method(float* A, float* b, float* x, int size);

float RTR = 0;
float PTAP = 0;
float RTR2 = 0;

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
    int iter = 10;

    float *AX = (float*)malloc(size * sizeof(float));
    float *R = (float*)malloc(size * sizeof(float));
    float *P = (float*)malloc(size * sizeof(float));
    float *AP = (float*)malloc(size * sizeof(float));
    float alpha = 0;
    float *R2 = (float*)malloc(size * sizeof(float));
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

int main() {
    double start = omp_get_wtime();
    float A[25] = {2, -1, 0, 0, 0,
                  -1, 2, -1, 0, 0, 
                  0, -1, 2, -1, 0,
                  0, 0, -1, 2, -1,
                  0, 0, 0, -1, 2};
    float b[5] = {1, 0, 0, 0, 0};
    float x[5] = {1, 1, 1, 1, 1};
    int size = 5;

    /*float A[9] = {2, -1, 0, -1, 2, -1, 0, -1, 2};
    float b[3] = {1, 0, 0};
    float x[3] = {1, 1, 1};
    int size = 3;*/

    omp_set_num_threads(8);

    CG_method(A, b, x, size);


    for(int i = 0; i < size; i++) {
        printf("%f ", x[i]);
    }

    double end = omp_get_wtime();
    printf("\ntime: %lf\n", end - start);

    return 0;
}
