#include <stdio.h>

#define N 10000
#define MAX_BLOCK_SZ 256

float cx[N];
float T[N];

float max_temperature = -1000.0;
float max_location = -1.0;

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
    size_t size = N*sizeof(double);
    cudaMalloc((void**)d_a, size); 
    cudaMalloc((void**)d_b, size);
}

void Free_Memory(float **d_a, float** d_b) {
    cudaFree(*d_a);
    cudaFree(*d_b);
}

void Load_Input_Data() {
    printf("Load the data from input.txt\n");

    FILE *fp = fopen("input.txt", "r");
    /*
        input.txt has data in this format:
        %g\t%g\n
        i.e. tab delimited with two columns  
        0.99925 2.49261e-29
        0.99935 2.48049e-29
        0.99945 2.47005e-29
        0.99955 2.46129e-29
        0.99965 2.45425e-29
        0.99975 2.44893e-29
        0.99985 2.44537e-29
        0.99995 2.44357e-29
        The first column is cx, 2nd column is T
        There are 10,000 lines of data.
        Please don't use the rewind() function.
        */
    for (int i = 0; i < N; ++i) {
        fscanf(fp, "%f\t%f", &cx[i], &T[i]);
    }
    fclose(fp);

}


__global__ void Find_Maximum_Temperature(float *cx_d, float *T_d) {
    __shared__ float temp[MAX_BLOCK_SZ];
    int tid = threadIdx.x;
    int i = blockIdx.x*blockDim.x + threadIdx.x;

    if(i < n) temp[I] = max(T[i])
    if(i < N) {
        if (T[i] > max_temperature) {
            max_temperature = T[i];
            max_location = cx[i];
        }
    }
    __syncthreads();
}

int main() {
    Set_GPU_Device(1);
    Load_Input_Data();
    float *cx_d, *T_d;
    Allocate_Memory(&cx_d, &T_d);
    Send_To_Device(&cx_d, &cx);
    Send_To_Device(&T_d, &T);

    Find_Maximum_Temperature();

    // Print the result. Do not change this string!
    printf("Max. temperature = %g at location = %g\n", max_temperature, max_location);
}
