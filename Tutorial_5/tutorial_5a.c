#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>

void genA(float domain, float interval) {  // domain 1, interval 0.1 or 0.01
    int N = domain / interval;  
    int gridsize = N * N;  // 矩陣大小 N^2 x N^2
    float* matrix = calloc(gridsize * gridsize, sizeof(float)); 

    #pragma omp parallel
    {
        #pragma omp for
        for (int i = 0; i < gridsize; i++) {
            matrix[i * gridsize + i] = 4;  // 對角線設為 4
    
            // 判斷並設置左、右、上、下的鄰接點
            if (i - 1 >= 0 && i % N != 0)  
                matrix[i * gridsize + (i - 1)] = -1;
            if (i + 1 < gridsize && (i + 1) % N != 0)  // 右邊的鄰接點
                matrix[i * gridsize + (i + 1)] = -1;
            if (i - N >= 0)  // 上方的鄰接點
                matrix[i * gridsize + (i - N)] = -1;
            if (i + N < gridsize)  // 下方的鄰接點
                matrix[i * gridsize + (i + N)] = -1;
        }
    }

    // save Matrix A
    FILE *file = fopen("matrixA.txt", "w");
    if (file == NULL) {
        printf("無法開啟檔案來寫入矩陣。\n");
        free(matrix);
        return;
    }

    for (int i = 0; i < gridsize * gridsize; i++) {
        fprintf(file, "%f ", matrix[i]);
    }

    // 2D presentation      
    // for (int i = 0; i < gridsize; i++) {
    //     for (int j = 0; j < gridsize; j++) {
    //         fprintf(file, "%6.1f ", matrix[i * gridsize + j]);  // 將矩陣寫入檔案
    //     }
    //     fprintf(file, "\n");  // 每列矩陣換行
    // }
    

    fclose(file);  // 關閉檔案

    free(matrix);  // 釋放記憶體

}

void genB(float domain, float interval) {
    int N = domain / interval;  
    int gridsize = N * N;  // 2D Square plate
    float* matrix = calloc(gridsize, sizeof(float));  

    #pragma omp parallel
    {
        #pragma omp for
        for(int i = 0; i < N; i++) {
            matrix[i * N + (N - 1)] = 1;
        }
    }

    // save Matrix A
    FILE *file = fopen("matrixB.txt", "w");
    if (file == NULL) {
        printf("無法開啟檔案來寫入矩陣。\n");
        free(matrix);
        return;
    }

    for (int i = 0; i < gridsize; i++) {
        fprintf(file, "%f ", matrix[i]);
    }

    // 2D presentation  
    // for (int i = 0; i < N; i++) {
    //     for (int j = 0; j < N; j++) {
    //         fprintf(file, "%6.1f ", matrix[i * N + j]);  // 將矩陣寫入檔案
    //     }
    //     fprintf(file, "\n");  // 每列矩陣換行
    // }
    

    fclose(file);  // 關閉檔案

    free(matrix);

}

int main() {
    int gridsize = 1;
    float interval = 0.01;

    double start = omp_get_wtime();

    genA(gridsize, interval);
    genB(gridsize, interval);

    double end = omp_get_wtime();
    printf("\ntime: %lf\n", end - start);

    return 0;
}
