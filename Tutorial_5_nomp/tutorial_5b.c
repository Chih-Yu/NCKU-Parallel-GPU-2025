#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <omp.h>

float* multi_matrix_vector(float* a, float* b, int size);
float* multi_vector_const(float* a, float n, int size);
float* add_vector(float* a, float* b, int size);
float* sub_vector(float* a, float* b, int size);
float multi_trans(float* transA, float* A, int size);
void CG_method(float* A, float* b, float* x, int size);
void readMatrixFromFile(const char* filename, float* matrix, int gridsize);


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

    double start = clock();
   //  #pragma omp parallel
   //  {
   //      CG_method(A, b, x, gridsize);
   //  }

   CG_method(A, b, x, gridsize);

    FILE *file = fopen("result.txt", "w");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            fprintf(file, "%10f ", x[i * N + j]);  // 將矩陣寫入檔案
        }
        fprintf(file, "\n");  // 每列矩陣換行
    }
    double end = clock();

    printf("\ntime: %lf\n", (end - start) / CLOCKS_PER_SEC);
    return 0;
}

float* multi_matrix_vector(float* a, float* b, int size) {
    float* result = (float*)calloc(size, sizeof(float));
    
    #pragma omp for
    for(int i = 0; i < size; i++) {
        for(int j = 0; j < size; j++) {
            result[i] += a[i * size + j] * b[j]; 
        }
    }
    return result;
}

float* multi_vector_const(float* a, float n, int size) {
    float* result = (float*)malloc(size * sizeof(float));

    #pragma omp for
    for(int i = 0; i < size; i++) {
        result[i] = a[i] * n;
    }
    return result;
}

float* add_vector(float* a, float* b, int size) {
    float* result = (float*)malloc(size * sizeof(float));

    #pragma omp for
    for(int i = 0; i < size; i++) {
        result[i] = a[i] + b[i];
    }
    return result;
}

float* sub_vector(float* a, float* b, int size) {
    float* result = (float*)malloc(size * sizeof(float));

    #pragma omp for
    for(int i = 0; i < size; i++) {
        result[i] = a[i] - b[i];
    }
    return result;
}

float multi_trans(float* transA, float* A, int size){
    // float result = 0;
    float multi_trans_result = 0;
    // #pragma omp for reduction(+:multi_trans_result)
    for(int i = 0; i < size; i++) {
        multi_trans_result += transA[i] * A[i];
    }
    return multi_trans_result;
}

void CG_method(float* A, float* b, float* x, int size) {
    int iter = 100;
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
