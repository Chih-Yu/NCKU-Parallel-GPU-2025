#include <stdio.h>
#include <stdlib.h>

void Set_GPU_Device(int device) {
    cudaSetDevice(device);
    printf("Using number %d GPU on the server\n", device);
}

void Allocate_Memory(float **h_a, float **h_b, float **d_a, float** d_b, float** d_c, int N) {
    size_t size = N*sizeof(float);
    cudaError_t Error;
    // Host memory
    *h_a = (float*)malloc(size); 
    *h_b = (float*)malloc(size); 
    // Device memory
    Error = cudaMalloc((void**)d_a, size); 
    // printf("CUDA error (malloc d_a) = %s\n", cudaGetErrorString(Error));
    Error = cudaMalloc((void**)d_b, size); 
    // printf("CUDA error (malloc d_b) = %s\n", cudaGetErrorString(Error));
    Error = cudaMalloc((void**)d_c, size); 
    // printf("CUDA error (malloc d_c) = %s\n", cudaGetErrorString(Error));
}

void Free_Memory(float **h_a, float **h_b, float **d_a, float **d_b, float **d_c) {
    if (*h_a) free(*h_a);
    if (*h_b) free(*h_b);
    if (*d_a) cudaFree(*d_a);
    if (*d_b) cudaFree(*d_b);
    if (*d_c) cudaFree(*d_c);
}

void Send_To_Device(float **d_a, float **h_a, int N) {
    // Size of data to send
    size_t size = N*sizeof(float);
    // Grab a error type
    cudaError_t Error;

    // Send A to the GPU
    Error = cudaMemcpy(*d_a, *h_a, size, cudaMemcpyHostToDevice); 
    printf("CUDA error (memcpy h_a -> d_a) = %s\n", cudaGetErrorString(Error));
}

void Get_From_Device(float **h_b, float **d_a, int N) {
    // Size of data to send
    size_t size = N*sizeof(float);
    // Grab a error type
    cudaError_t Error;
    // Send d_a to the host variable h_b
    Error = cudaMemcpy(*h_b, *d_a, size, cudaMemcpyDeviceToHost);
    printf("CUDA error (memcpy d_a -> h_b) = %s\n", cudaGetErrorString(Error));
}

void Device_to_Device(float **d_b, float **d_a, int N){
    // Size of data to send
    size_t size = N*sizeof(float);
    // Grab a error type
    cudaError_t Error;
    // Send d_a to the host variable h_b
    Error = cudaMemcpy(*d_b, *d_a, size, cudaMemcpyDeviceToDevice);
    // printf("CUDA error (memcpy d_a -> d_b) = %s\n", cudaGetErrorString(Error));
}

__global__ void compute_temperature(float *d_Body, float *d_T, float *d_Tnew, 
int NX, int NY, float L, float H, float DT) {

    float a0 = 18.8e-6;   // Steel
    float a1 = 165e-6;  // Silver

    float DX = L / NX;
    float DY = H / NY;

    int N = NX * NY;

    int i = blockDim.x * blockIdx.x + threadIdx.x;

    if(i < N) {
        // int ycell=(int)i/NY;
        // int xcell=i-ycell*NX;
        int ycell = i / NX;
        int xcell = i % NX;

        float TL, TR, TD, TU;
        float aL, aR, aD, aU;

        float TC = d_T[i];
        float ac = (d_Body[i] == 0) * a0 + (d_Body[i] == 1) * a1;

        // right edge
        if(xcell == (NX - 1)) {
            TR = 1000;
            aR = (d_Body[i] == 0) * a0 + (d_Body[i] == 1) * a1;
        } else {
            TR = d_T[i + 1];
            aR = (d_Body[i + 1] == 0) * a0 + (d_Body[i + 1] == 1) * a1;
        }

        // left edge
        if(xcell == 0) {
            TL = 300;
            aL = (d_Body[i] == 0) * a0 + (d_Body[i] == 1) * a1;
        } else {
            TL = d_T[i - 1];
            aL = (d_Body[i - 1] == 0) * a0 + (d_Body[i - 1] == 1) * a1;
        }

        // top edge
        if(ycell == (NY - 1)) {
            TU = d_T[i];
            aU = (d_Body[i] == 0) * a0 + (d_Body[i] == 1) * a1;
        } else {
            TU = d_T[i + NX];
            aU = (d_Body[i + NX] == 0) * a0 + (d_Body[i + NX] == 1) * a1;
        }

        // down edge
        if(ycell == 0) {
            TD = d_T[i];
            aD = (d_Body[i] == 0) * a0 + (d_Body[i] == 1) * a1;
        } else {
            TD = d_T[i - NX];
            aD = (d_Body[i - NX] == 0) * a0 + (d_Body[i - NX] == 1) * a1;
        }

        d_Tnew[i] = d_T[i] 
        + (2.0 / ((1.0 / ac) + (1.0 / aR))) * (DT / (DX * DX)) * (TR - TC)
        - (2.0 / ((1.0 / ac) + (1.0 / aL))) * (DT / (DX * DX)) * (TC - TL)
        + (2.0 / ((1.0 / ac) + (1.0 / aU))) * (DT / (DY * DY)) * (TU - TC)
        - (2.0 / ((1.0 / ac) + (1.0 / aD))) * (DT / (DY * DY)) * (TC - TD);

    }

}

void call_GPU_function(float *d_Body, float *d_T, float *d_Tnew, 
int NX, int NY, float L, float H, float DT) {
    int N = NX * NY;
    int threadsPerBlock = 128;
    // int threadsPerBlock = 256;
    int blocksPerGrid = (N + threadsPerBlock - 1) / threadsPerBlock;
    compute_temperature<<<blocksPerGrid, threadsPerBlock>>>(d_Body, d_T, d_Tnew, NX, NY, L, H, DT);
}
