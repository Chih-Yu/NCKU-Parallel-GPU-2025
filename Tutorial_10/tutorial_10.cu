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
    size_t size = N*sizeof(float);
    cudaError_t Error;

    // Send A to the GPU
    Error = cudaMemcpy(*d_a, *h_a, size, cudaMemcpyHostToDevice); 
    printf("CUDA error (memcpy h_a -> d_a) = %s\n", cudaGetErrorString(Error));
}

void Get_From_Device(float **h_b, float **d_a, int N) {
    size_t size = N*sizeof(float);
    cudaError_t Error;
    // Send d_a to the host variable h_b
    Error = cudaMemcpy(*h_b, *d_a, size, cudaMemcpyDeviceToHost);
    printf("CUDA error (memcpy d_a -> h_b) = %s\n", cudaGetErrorString(Error));
}

void Device_to_Device(float **d_b, float **d_a, int N){
    size_t size = N*sizeof(float);
    cudaError_t Error;
    Error = cudaMemcpy(*d_b, *d_a, size, cudaMemcpyDeviceToDevice);
    // printf("CUDA error (memcpy d_a -> d_b) = %s\n", cudaGetErrorString(Error));
}
/*
__global__ void compute_temperature(float *d_Body, float *d_T, float *d_Tnew, 
int NX, int NY, float L, float H, float DT, int step) {

    float a0 = 4.0211e-6;   // Steel

    float DX = L / NX;
    float DY = H / NY;

    int N = NX * NY;

    int i = blockDim.x * blockIdx.x + threadIdx.x;

    float rpm = 100;
    float d_radius = DT * rpm * 2 * M_PI / 60; 

    float r_pad = 0.005;
    float r_heat = 0.08;
    float total_radius = d_radius * step;
    float heat_x = 0.09 + r_heat * cos(total_radius);
    float heat_y = 0.09 + r_heat * sin(total_radius);

    float q_flux = 12000.0f; // W/m^2
    float dQ = q_flux * DX * DY * DT; // 每格吸收的熱量 (Joule)
    float delta_T = dQ / (8050.0f * 502.0f * 0.002f); // ΔT = Q / (ρ c V)

    
    if(i < N) {
        // int ycell=(int)i/NY;
        // int xcell=i-ycell*NX;
        int ycell = i / NX;
        int xcell = i % NX;

        float dx = (xcell + 0.5f) * DX;
        float dy = (ycell + 0.5f) * DY;

        float dist_2_heat2 = (dx - heat_x) * (dx - heat_x) + (dy - heat_y) * (dy - heat_y);

        if(dist_2_heat2 <= r_pad * r_pad && d_Body[i] == 1) {
            d_T[i] += delta_T;
        }

        // float TL, TR, TD, TU;
        // float TC = d_T[i];

        // // right edge
        // if(xcell == (NX - 1)) {
        //     TR = TC;
        // } else if (d_Body[i + 1] == 1) {
        //     TR = d_T[i + 1];
        // } else {
        //     // air
        //     TR = TC;
        // }

        // // left edge
        // if(xcell == 0) {
        //     TL = TC;
        // } else if (d_Body[i - 1] == 1){
        //     TL = d_T[i - 1];
        // } else {
        //     // air
        //     TL = TC;
        // }

        // // top edge
        // if(ycell == (NY - 1)) {
        //     TU = TC;
        // } else if (d_Body[i + NX] == 1){
        //     TU = d_T[i + NX];
        // } else {
        //     TU = TC;
        // }

        // // down edge
        // if(ycell == 0) {
        //     TD = TC;
        // } else if (d_Body [i - NX] == 1){
        //     TD = d_T[i - NX];
        // } else {
        //     TD = TC;
        // }

        // d_Tnew[i] = d_T[i] 
        // + (2.0 / ((1.0 / a0) + (1.0 / a0))) * (DT / (DX * DX)) * (TR - TC)
        // - (2.0 / ((1.0 / a0) + (1.0 / a0))) * (DT / (DX * DX)) * (TC - TL)
        // + (2.0 / ((1.0 / a0) + (1.0 / a0))) * (DT / (DY * DY)) * (TU - TC)
        // - (2.0 / ((1.0 / a0) + (1.0 / a0))) * (DT / (DY * DY)) * (TC - TD);
        d_Tnew[i] = d_T[i];

    }

}
*/

__global__ void compute_temperature(float *d_Body, float *d_T, float *d_Tnew, 
int NX, int NY, float L, float H, float DT, int step) {

    float a0 = (16.25 / (8050 * 502));   // Thermal diffusivity for steel (m^2/s)
    float DX = L / NX;
    float DY = H / NY;
    int N = NX * NY;

    float rpm = 100.0f;
    float d_radius = DT * rpm * 2.0f * M_PI / 60.0f; 

    float r = 0.005f;                     // Heat source radius
    float total_theta = d_radius * step;  // Total rotation angle (radians)
    float heat_x = 0.09f + 0.08f * cos(total_theta); // center_x + R*cos
    float heat_y = 0.09f + 0.08f * sin(total_theta); // center_y + R*sin

    float q_flux = 12000.0f; // W/m^2
    float delta_T = (q_flux * DT) / (502 * r * r * M_PI * 0.002 * 8050); // Q / ms
    float mass = 8050.0f * DX * DY * 0.002f;

    int i = blockDim.x * blockIdx.x + threadIdx.x;

    if(i < N) {
        int ycell = i / NX;
        int xcell = i % NX;

        float dx = xcell * DX; // (m)
        float dy = ycell * DY; // (m)

        float dist2 = (dx - heat_x)*(dx - heat_x) + (dy - heat_y)*(dy - heat_y);

        // Heat Source
        if(dist2 <= r * r && d_Body[i] == 1) {
            d_T[i] += delta_T;
        }

        // convection
        float TL, TR, TD, TU;
        float TC = d_T[i];

        if(d_Body[i] == 1) {
            // right edge
            if(xcell == (NX - 1)) {
                TR = TC;
            } else if (d_Body[i + 1] == 1) {
                TR = d_T[i + 1];
            } else {
                // air
                TR = TC;
            }

            // left edge
            if(xcell == 0) {
                TL = TC;
            } else if (d_Body[i - 1] == 1){
                TL = d_T[i - 1];
            } else {
                // air
                TL = TC;
            }

            // top edge
            if(ycell == (NY - 1)) {
                TU = TC;
            } else if (d_Body[i + NX] == 1){
                TU = d_T[i + NX];
            } else {
                TU = TC;
            }

            // down edge
            if(ycell == 0) {
                TD = TC;
            } else if (d_Body [i - NX] == 1){
                TD = d_T[i - NX];
            } else {
                TD = TC;
            }

            d_Tnew[i] = TC + a0 * DT * ((TR - 2 * TC + TL) / (DX * DX) + (TU - 2 * TC + TD) / (DY * DY));
 
        } else {
            d_Tnew[i] = d_T[i];
        }

        // cooling
        if (d_Body[i] ==1){
		    float disk_R = sqrt((dx - 0.09) * (dx - 0.09) + (dy - 0.09) * (dy - 0.09));
		    float V = 2.0 * M_PI * disk_R * (100.0 / 60.0);
		    float Re = (2.0 * 1.25 * M_PI * disk_R * V) / 1.81e-5;
		    float h = (0.664 * sqrt(Re) * pow(0.7, (1 / 3)) * 0.026) / (2.0 * M_PI * disk_R);
		    float dQ = DT * DX * DY * h * (d_Tnew[i] - 300.0);
		    float del_T = dQ / (mass * 502.0);
		    d_Tnew[i] = d_Tnew[i] - del_T;
		}
    
        
    }
}

void call_GPU_function(float *d_Body, float *d_T, float *d_Tnew, 
int NX, int NY, float L, float H, float DT, int step) {
    int N = NX * NY;
    int threadsPerBlock = 128;
    // int threadsPerBlock = 256;
    int blocksPerGrid = (N + threadsPerBlock - 1) / threadsPerBlock;
    compute_temperature<<<blocksPerGrid, threadsPerBlock>>>(d_Body, d_T, d_Tnew, NX, NY, L, H, DT, step);
}





