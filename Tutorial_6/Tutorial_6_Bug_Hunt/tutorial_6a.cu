#include <stdio.h>
#include <stdlib.h>
#include <cuda_runtime.h>

#define N 10000

void Allocate_Memory(float **h_a, float **d_a, int N) {
    size_t size = N * sizeof(float);
    cudaError_t Error;

    // Host memory
    *h_a = (float *)malloc(size);

    // Device memory
    Error = cudaMalloc((void **)d_a, size);
    printf("CUDA error (malloc d_a) = %s\n", cudaGetErrorString(Error));
}

void Free_Memory(float **h_a, float **d_a) {
    if (*h_a) free(*h_a);
    if (*d_a) cudaFree(*d_a);
}

int main() {
    float *h_T = NULL, *d_T = NULL;
    float *d_Tnew = NULL;
    int *h_Body = NULL, *d_Body = NULL;

    // 分配 h_T 和 d_T（使用已給的函數）
    Allocate_Memory(&h_T, &d_T, N);

    // 分配 d_Tnew
    cudaError_t err = cudaMalloc((void **)&d_Tnew, N * sizeof(float));
    printf("CUDA error (malloc d_Tnew) = %s\n", cudaGetErrorString(err));

    // 分配 h_Body
    h_Body = (int *)malloc(N * sizeof(int));
    if (h_Body == NULL) {
        printf("Host memory allocation failed for h_Body\n");
        return 1;
    }

    // 分配 d_Body
    err = cudaMalloc((void **)&d_Body, N * sizeof(int));
    printf("CUDA error (malloc d_Body) = %s\n", cudaGetErrorString(err));

    // 初始化 h_T 為 1.0f，h_Body 為 0
    for (int i = 0; i < N; ++i) {
        h_T[i] = 1.0f;
        h_Body[i] = 0;
    }

    // 將 h_T 寫入檔案
    FILE *fout = fopen("output.txt", "w");
    if (fout == NULL) {
        printf("Failed to open file for writing.\n");
        return 1;
    }

    for (int i = 0; i < N; ++i) {
        fprintf(fout, "%f\n", h_T[i]);
    }
    fclose(fout);
    printf("h_T.txt\n");

    // 釋放記憶體
    Free_Memory(&h_T, &d_T);
    if (d_Tnew) cudaFree(d_Tnew);
    if (h_Body) free(h_Body);
    if (d_Body) cudaFree(d_Body);

    return 0;
}

