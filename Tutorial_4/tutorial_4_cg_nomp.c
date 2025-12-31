
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
// #include <omp.h>


float* multi_matrix_vector(float* a, float* b, int size);
float* multi_vector_const(float* a, float n, int size);
float* add_vector(float* a, float* b, int size);
float* sub_vector(float* a, float* b, int size);
float multi_trans(float* transA, float* A, int size);
void CG_method(float* A, float* b, float* x, int size);


float* multi_matrix_vector(float* a, float* b, int size) {
    float* result = (float*)calloc(size, sizeof(float));
    for(int i = 0; i < size; i++) {
        for(int j = 0; j < size; j++) {
            result[i] += a[i * size + j] * b[j]; 
        }
    }
    return result;
}

float* multi_vector_const(float* a, float n, int size) {
    float* result = (float*)malloc(size * sizeof(float));
    for(int i = 0; i < size; i++) {
        result[i] = a[i] * n;
    }
    return result;
}

float* add_vector(float* a, float* b, int size) {
    float* result = (float*)malloc(size * sizeof(float));
    for(int i = 0; i < size; i++) {
        result[i] = a[i] + b[i];
    }
    return result;
}

float* sub_vector(float* a, float* b, int size) {
    float* result = (float*)malloc(size * sizeof(float));
    for(int i = 0; i < size; i++) {
        result[i] = a[i] - b[i];
    }
    return result;
}

float multi_trans(float* transA, float* A, int size){
    float result = 0;
    for(int i = 0; i < size; i++) {
        result += transA[i] * A[i];
    }
    return result;
}

void CG_method(float* A, float* b, float* x, int size) {
    int iter = 10;
    float* r;
    float* Ax;
    float* p = (float*)malloc(size * sizeof(float));
    float* Ap;
    float PTAP = 0;
    float rTr = 0;
    float* rTr_record = (float*)malloc(iter * sizeof(float));
    float alpha = 0;
    float beta = 0;
    float new_rTr = 0;

    Ax = multi_matrix_vector(A, x, size);
    r = sub_vector(b, Ax, size);
    // p = r;
    for(int i = 0; i < size; i++) {
        p[i] = r[i];
    }

    for(int i = 0; i < iter; i++) {
        // Step 2: compute AP
        Ap = multi_matrix_vector(A, p, size);

        // Step 3 Compute PTAP
        PTAP = multi_trans(p, Ap, size);

        // Step 4 Compute RTR
        rTr = multi_trans(r, r, size);
        rTr_record[i] = rTr;

        // Step 5 Compute alpha
        alpha = rTr / PTAP;

        // Step 6 Compute new x
        float* alphaP = multi_vector_const(p, alpha, size);
        float* tempX = add_vector(x, alphaP, size); 
        for(int i = 0; i < size; i++) {
            x[i] = tempX[i];
        }
        free(tempX); free(alphaP);

        // Step 7 Compute new Residual
        float* alphaAp = multi_vector_const(Ap, alpha, size);
        float* tempR = sub_vector(r, alphaAp, size);
        for(int i = 0; i < size; i++) {
            r[i] = tempR[i];
        }
        // memcpy(r, tempR, size * sizeof(float));
        free(tempR); free(alphaAp);

        // Step 8 Compute beta
        new_rTr = multi_trans(r, r, size);
        beta = new_rTr / rTr;

        // Step 9 Update P
        float* betaP = (float*)malloc(size * sizeof(float));
        betaP = multi_vector_const(p, beta, size);
        float* tempP = (float*)malloc(size * sizeof(float));
        tempP = add_vector(r, betaP, size);
        for(int i = 0; i < size; i++) {
            p[i] = tempP[i];
        }
        free(betaP); free(tempP);
    }
    free(r);
    free(p);
        
}

int main() {
    // double start = omp_get_wtime();
    /*float A[25] = {2, -1, 0, 0, 0,
                  1, -2, 1, 0, 0, 
                  0, 1, -2, 1, 0,
                  0, 0, 1, -2, 1,
                  0, 0, 0, 1, -2};
    float b[5] = {1, 0, 0, 0, 0};
    float x[5] = {1, 1, 1, 1, 1};
    int size = 5;*/

    float A[9] = {2, -1, 0, -1, 2, -1, 0, -1, 2};
    float b[3] = {1, 0, 0};
    float x[3] = {1, 1, 1};
    int size = 3;


    CG_method(A, b, x, size);

    for(int i = 0; i < size; i++) {
        printf("%f ", x[i]);
    }
    // double end = omp_get_wtime();
    // printf("\ntime: %lf\n", end - start);

    return 0;
}