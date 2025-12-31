#include <stdio.h>
#include <stdlib.h>

#define NX 1000
#define NY 1000
#define N (NX*NY)
#define L 1.0
#define H 1.0
#define DX (L/NX)
#define DY (H/NY)
#define Re 100
#define Pr 0.7
#define U 1.0
#define DT 0.00001
#define NO_STEPS 100000

#define MAX_BLOCK_SZ 256

float *Temp; // Temperature
float *Temp_new; // New temperature

void Set_GPU_Device(int device) {
    cudaSetDevice(device);
    printf("Using number %d GPU on the server\n", device);
}

void Send_To_Device(float **d_a, float **h_a) {
    size_t size = N*sizeof(float);
    cudaError_t Error;

    // Send A to the GPU
    Error = cudaMemcpy(*d_a, *h_a, size, cudaMemcpyHostToDevice); 
    printf("CUDA error (memcpy h_a -> d_a) = %s\n", cudaGetErrorString(Error));
}

void Device_to_Device(float **d_b, float **d_a){
    size_t size = N*sizeof(float);
    cudaMemcpy(*d_b, *d_a, size, cudaMemcpyDeviceToDevice);
}

void Get_From_Device(float **h_a, float **d_a) {
    size_t size = N*sizeof(float);
    cudaError_t Error;
    // Send d_a to the host variable h_b
    Error = cudaMemcpy(*h_a, *d_a, size, cudaMemcpyDeviceToHost);
    printf("CUDA error (memcpy d_a -> h_b) = %s\n", cudaGetErrorString(Error));
}


void Allocate_Memory(float **d_a, float** d_b) {
    Temp = (float*)malloc(N*sizeof(float));
    Temp_new = (float*)malloc(N*sizeof(float));
    size_t size = N*sizeof(double);
    cudaMalloc((void**)d_a, size); 
    cudaMalloc((void**)d_b, size);
}

void Free_Memory(float **d_a, float** d_b) {
    free(Temp);
    free(Temp_new);
    cudaFree(*d_a);
    cudaFree(*d_b);
}

void Init() {
    // Set T to be 0 everywhere
    for (int i = 0; i < N; i++) {
        Temp[i] = 0.0;
    }
}

void Save_Results() {
    FILE *pFile;
    pFile = fopen("results.txt", "w");
    for (int i = 0; i < N; i++) {
        int xcell = (int)i/NY;
        int ycell = i - xcell*NY;
        float cx = (xcell+0.5)*DX;
        float cy = (ycell+0.5)*DY;
        fprintf(pFile, "%g\t%g\t%g\n", cx, cy, Temp[i]);
    }
    fclose(pFile);
}


float Compute_Velocity(float x, float y) {
    // Estimate the velocity based on the boundary layer thickness
    float BL = 5.0*x/sqrtf(Re);
    if (y > BL) {
        return U;
    } else {
        return U*sin(0.5*3.14159*y/BL);
    }
}

__device__ float Compute_Velocity_GPU(float x, float y) {
    float BL = 5.0f * x / sqrtf((float)Re);
    if (y > BL) {
        return U;
    } else {
        return U * sinf(0.5f * 3.14159f * y / BL);
    }
}

__global__ void Compute_Temperature_GPU(float *d_Temp, float *d_Temp_new) {
    int i = blockIdx.x * blockDim.x + threadIdx.x; 

    if(i < N) {
        // int ix = i / NY;
        // int iy = i % NY;

        int ix = (int)i/NY;
        int iy = i - ix*NY;

        int index = iy + ix * NY;

        float cx = (ix + 0.5) * DX;
        float cy = (iy + 0.5) * DY;

        float xvel = Compute_Velocity_GPU(cx, cy);

        float TC = d_Temp[index];
        float TL, TR, FL, FR;
        // Set TL
        if (ix == 0) {
            TL = 0;
        } else {
            TL = d_Temp[index - NY];
        }
        // Set TR
        if (ix == (NX-1)) {
            TR = TC;
        } else {
            TR = d_Temp[index + NY];
        }

        // Left Flux using Upwind and Central Difference
        FL = xvel * TL - (1.0/(Re*Pr))*(TC - TL)/DX;
        // Right Flux
        FR = xvel * TR - (1.0/(Re*Pr))*(TR - TC)/DX;
        // Update T using Upwind and Central Difference
        float temp_x = d_Temp[index] - (DT / DX) * (FR - FL);

        // Now for the Y direction; we neglect yvel, so we just have diffusion
        // Set TL
        if (iy == 0) {
            TL = 1.0;
        } else {
            TL = d_Temp[index-1];
        }
        // Set TR, force 0
        if (iy == (NY - 1)) {
            TR = 0.0;
        } else {
            TR = d_Temp[index+1];
        }

        FL = - (1.0f / (Re * Pr)) * (TC - TL) / DY;
        FR = - (1.0f / (Re * Pr)) * (TR - TC) / DY;
        float temp_y = - (DT / DY) * (FR - FL);

        d_Temp_new[index] = temp_x + temp_y;

    }
}


void Solve(float *d_Temp, float *d_Temp_new) {
    int threadsPerBlock = MAX_BLOCK_SZ;
    int blocksPerGrid = (N + threadsPerBlock - 1) / threadsPerBlock;

    for (int step = 0; step < NO_STEPS; step++) {
        Compute_Temperature_GPU<<<blocksPerGrid, threadsPerBlock>>>(d_Temp, d_Temp_new);
        Device_to_Device(&d_Temp, &d_Temp_new);
    }

}

void old_Solve() {
    
    // Take time steps
    for (int step = 0; step < NO_STEPS; step++) {

        // Compute the new T value in each cell
        for (int i = 0; i < NX; i++) {
            for (int j = 0; j < NY; j++) { 
                int index = j + i*NY;
                
                float cx = (i+0.5)*DX;
                float cy = (j+0.5)*DY;
                float xvel = Compute_Velocity(cx, cy);

                float TC = Temp[index];
                float TL, TR, FL, FR;
                // Set TL
                if (i == 0) {
                    TL = 0;
                } else {
                    TL = Temp[index-NY];
                }
                // Set TR
                if (i == (NX-1)) {
                    TR = TC;
                } else {
                    TR = Temp[index+NY];
                }

                // Left Flux using Upwind and Central Difference
                FL = xvel*TL - (1.0/(Re*Pr))*(TC - TL)/DX;
                // Right Flux
                FR = xvel*TR - (1.0/(Re*Pr))*(TR - TC)/DX;
                // Update T using Upwind and Central Difference
                Temp_new[index] = Temp[index] - (DT/DX)*(FR-FL);

                // Now for the Y direction; we neglect yvel, so we just have diffusion
                // Set TL
                if (j == 0) {
                    TL = 1.0;
                } else {
                    TL = Temp[index-1];
                }
                // Set TR, force 0
                if (j == (NY-1)) {
                    TR = 0.0;
                } else {
                    TR = Temp[index+1];
                }
                // Left Flux using Central Difference
                FL = -(1.0/(Re*Pr))*(TC - TL)/DX;
                // Right Flux
                FR = -(1.0/(Re*Pr))*(TR - TC)/DX;
                // Update T using Central Difference
                Temp_new[index] += - (DT/DY)*(FR-FL);
            }
        }

        // Now update the temperature
        for (int i = 0; i < N; i++) {
            Temp[i] = Temp_new[i];
        }
    }
}

int main() {

    Set_GPU_Device(1); // select a GPU to use

    float *d_Temp, *d_Temp_new; 
    Allocate_Memory(&d_Temp, &d_Temp_new);
    Init();
    Send_To_Device(&d_Temp, &Temp);
    Solve(d_Temp, d_Temp_new);
    Get_From_Device(&Temp, &d_Temp);
    Save_Results();
    Free_Memory(&d_Temp, &d_Temp_new);
}