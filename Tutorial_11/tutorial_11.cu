#include <stdio.h>
#include <stdlib.h>

#define MAX_BLOCK_SZ 256

void Set_GPU_Device(int device) {
    cudaSetDevice(device);
    printf("Using number %d GPU on the server\n", device);
}

void Allocate_Memory(double **h_a, double **h_b, double **d_a, double** d_b, double** d_c, int N) {
    size_t size = N*sizeof(double);
    // cudaError_t Error;
    // Host memory
    *h_a = (double*)malloc(size); 
    *h_b = (double*)malloc(size); 
    // Device memory
    cudaMalloc((void**)d_a, size); 
    cudaMalloc((void**)d_b, size);
    cudaMalloc((void**)d_c, size); 
}

void Allocate_GPU_Memory_int(int **d, int N){
    size_t size = N*sizeof(int);
    cudaError_t Error;
    Error = cudaMalloc((void**)d, size);
    printf("CUDA error (Memory Allocate) = %s\n", cudaGetErrorString(Error));
}

void Allocate_GPU_Memory(double **d, int N, const char *variable){
    size_t size = N*sizeof(double);
    cudaError_t Error;
    Error = cudaMalloc((void**)d, size);
    printf("CUDA error (malloc %s) = %s\n", variable, cudaGetErrorString(Error));
}

void Allocate_GPU_Memory_Float_value(double **d, const char *variable) {
    size_t size = sizeof(double);
    cudaError_t Error = cudaMalloc((void**)d, size);
    printf("CUDA error (malloc %s) = %s\n", variable, cudaGetErrorString(Error));
}


void Free_Memory(double **h_a, double **h_b, double **d_a, double **d_b, double **d_c) {
    if (*h_a) free(*h_a);
    if (*h_b) free(*h_b);
    if (*d_a) cudaFree(*d_a);
    if (*d_b) cudaFree(*d_b);
    if (*d_c) cudaFree(*d_c);
}

void Send_To_Device_int(int **d_a, int **h_a, int N) {
    size_t size = N*sizeof(int);
    cudaError_t Error;

    // Send A to the GPU
    Error = cudaMemcpy(*d_a, *h_a, size, cudaMemcpyHostToDevice); 
    printf("CUDA error (memcpy h_a -> d_a) = %s\n", cudaGetErrorString(Error));
}

void Send_To_Device(double **d_a, double **h_a, int N) {
    size_t size = N*sizeof(double);
    cudaError_t Error;

    // Send A to the GPU
    Error = cudaMemcpy(*d_a, *h_a, size, cudaMemcpyHostToDevice); 
    printf("CUDA error (memcpy h_a -> d_a) = %s\n", cudaGetErrorString(Error));
}

void Get_From_Device(double **h_a, double **d_a, int N) {
    size_t size = N*sizeof(double);
    cudaError_t Error;
    // Send d_a to the host variable h_b
    Error = cudaMemcpy(*h_a, *d_a, size, cudaMemcpyDeviceToHost);
    printf("CUDA error (memcpy d_a -> h_b) = %s\n", cudaGetErrorString(Error));
}

void Get_From_Device_Value(double* h_a, double* d_a) {
    cudaMemcpy(h_a, d_a, sizeof(double), cudaMemcpyDeviceToHost);
}

void Get_From_Device_Value_command(double* h_a, double* d_a, const char *variable) {
    cudaError_t Error;

    Error = cudaMemcpy(h_a, d_a, sizeof(double), cudaMemcpyDeviceToHost);
    printf("CUDA error (memcpy %s) = %s\n",variable, cudaGetErrorString(Error));
}

void Device_to_Device(double **d_b, double **d_a, int N){
    size_t size = N*sizeof(double);
    // cudaError_t Error;
    cudaMemcpy(*d_b, *d_a, size, cudaMemcpyDeviceToDevice);
    // Error = cudaMemcpy(*d_b, *d_a, size, cudaMemcpyDeviceToDevice);
    // printf("CUDA error (memcpy d_a -> d_b) = %s\n", cudaGetErrorString(Error));
}

__global__ void GPU_Vector_Times_Constant(double *a, double C, int N) {
    int i = blockDim.x * blockIdx.x + threadIdx.x;
    if (i < N) {
        a[i] = C*a[i];
    }
}

void Vector_Times_Constant(double *d_a, double C, int N) {
    int threadsPerBlock = MAX_BLOCK_SZ;
    int blocksPerGrid = (N + threadsPerBlock - 1) / threadsPerBlock;
    GPU_Vector_Times_Constant<<<blocksPerGrid, threadsPerBlock>>>(d_a, C, N);
}

__global__ void GPU_Matrix_Times_Vector(int N, int *row_start, int *col_idx, double *vals, 
double *vec, double *result){
    int row = blockIdx.x * blockDim.x + threadIdx.x;
    if (row < N) {
        double dot = 0.0f;
        int row_start_idx = row_start[row];
        int row_end_idx = row_start[row + 1];
        for (int i = row_start_idx; i < row_end_idx; ++i) {
            dot += vals[i] * vec[col_idx[i]];
        }
        result[row] = dot;
    }
}

void Matrix_Times_Vector(int N, int *row_start, int *col_idx, double *vals, 
double *vec, double *result) {
    int threadsPerBlock = MAX_BLOCK_SZ;
    int blocksPerGrid = (N + threadsPerBlock - 1) / threadsPerBlock;
    GPU_Matrix_Times_Vector<<<blocksPerGrid, threadsPerBlock>>>(N, row_start, col_idx, vals, vec, result);
}

__global__ void GPU_Partial_Dot_Product(double *x, double *y, double *z, const int n) {
    __shared__ double temp[MAX_BLOCK_SZ];	
    int i = blockDim.x*blockIdx.x + threadIdx.x;	// Global index
    int I = threadIdx.x;							// Local thread index

    if (i < n) temp[I] = x[i]*y[i];	

    __syncthreads();

    for (int stride = blockDim.x/2; stride > 0; stride = stride/2) {
        if (I < stride) {
            temp[I] += temp[I + stride];
        } else {
            temp[I] = 0.0;
        }
        // Force another thread syncronization
        __syncthreads();
    }

    // Store the result in z
    // Each block will store one number
    if (I == 0) z[blockIdx.x] = temp[0];
}

void Partial_Dot_Product(double *d_a, double *d_b, double *d_c, const int N) {
    int threadsPerBlock = MAX_BLOCK_SZ;
    int blocksPerGrid = (N + threadsPerBlock - 1) / threadsPerBlock;
    GPU_Partial_Dot_Product<<<blocksPerGrid, MAX_BLOCK_SZ>>>(d_a, d_b, d_c, N);
}

__global__ void GPU_Finalize_Dot_Product(double *partial_z, double *final_result, int N) {
    int threadsPerBlock = MAX_BLOCK_SZ;
    int blocksPerGrid = (N + threadsPerBlock - 1) / threadsPerBlock;
    double sum = 0;
    for (int i = 0; i < blocksPerGrid; i++) {
        sum += partial_z[i];
    }
    *final_result = sum;
}

void Finalize_Dot_Product(double *partial_z, double *final_result, int N) {
    GPU_Finalize_Dot_Product<<<1, 1>>>(partial_z, final_result, N);
}

__global__ void GPU_Division(double *A, double *B, double *result) {
    *result = (*A) / (*B);
}

// void GPU_Division(double *A, double *B, double *result) {
//     GPU_Division<<<1, 1>>>(A, B, result);
// }

__global__ void Vector_Subtract(const double *a, const double *b, double *out, int N) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < N) out[i] = a[i] - b[i];
}

// __global__ void Vector_Add_Scale(const double *a, const double *b, double *out, double alpha, int N) {
//     int i = blockIdx.x * blockDim.x + threadIdx.x;
//     if (i < N) out[i] = a[i] + alpha * b[i];
// }

__global__ void update_X(double* X, double* P, double alpha, int N) {
    int i = threadIdx.x + blockIdx.x * blockDim.x;
    if (i < N) {
        X[i] = X[i] + alpha * P[i];
    }
}

__global__ void update_R(double* R_new, double* R, double* AP, double alpha, int N) {
    int i = threadIdx.x + blockIdx.x * blockDim.x;
    if (i < N) {
        R_new[i] = R[i] - alpha * AP[i];
    }
}

__global__ void update_P(double* P, double* R, double beta, int N) {
    int i = threadIdx.x + blockIdx.x * blockDim.x;
    if (i < N) {
        P[i] = R[i] + beta * P[i];
    }
}

// __global__ void update_P(double* P_new, double* R, double* P_old, double beta, int N) {
//     int i = threadIdx.x + blockIdx.x * blockDim.x;
//     if (i < N) {
//         P_new[i] = R[i] + beta * P_old[i];
//     }
// }


void CG_method(double* element_value_d, int* element_column_d, int* row_start_d, 
double* X_d, double* b_d, int N, int iter) {
    int threadsPerBlock = MAX_BLOCK_SZ;
    int blocksPerGrid = (N + threadsPerBlock - 1) / threadsPerBlock;

    double* test_X = (double*)malloc(N* sizeof(double));
    // double test_Y = 0;
    
    double *R_d, *Rnew_d, *P_d, *Pnew_d, *AP_d, *AX_d;
    Allocate_GPU_Memory(&R_d, N, "R_d");
    Allocate_GPU_Memory(&Rnew_d, N, "Rnew_d");
    Allocate_GPU_Memory(&P_d, N, "P_d");
    Allocate_GPU_Memory(&Pnew_d, N, "Pnew_d");
    Allocate_GPU_Memory(&AP_d, N, "AP_d");
    Allocate_GPU_Memory(&AX_d, N, "AX_d");

    double *partial_dot_d;
    Allocate_GPU_Memory(&partial_dot_d, N, "partial_dot_d");

    double* R_iter_h = (double*)malloc(iter * sizeof(double));

    double alpha_h, beta_h;
    double *RTR, *RTR_new, *PTAP, *alpha, *beta;
    Allocate_GPU_Memory_Float_value(&RTR, "RTR");
    Allocate_GPU_Memory_Float_value(&RTR_new, "RTR_new");
    Allocate_GPU_Memory_Float_value(&PTAP, "PTAP");
    Allocate_GPU_Memory_Float_value(&alpha, "alpha");
    Allocate_GPU_Memory_Float_value(&beta, "beta");

    // Initial AX = A * X
    Matrix_Times_Vector(N, row_start_d, element_column_d, element_value_d, X_d, AX_d);
    // R = b - A * X
    Vector_Subtract<<<blocksPerGrid, threadsPerBlock>>>(b_d, AX_d, R_d, N);
    // P_0 = R_0
    Device_to_Device(&P_d, &R_d, N);
    
    int final_iter = 0;
    for(int i = 0; i < iter; i++) {
        // RTR
        Partial_Dot_Product(R_d, R_d, partial_dot_d, N);
        Finalize_Dot_Product(partial_dot_d, RTR, N);

        // AP
        Matrix_Times_Vector(N, row_start_d, element_column_d, element_value_d, P_d, AP_d);

        // PTAP
        Partial_Dot_Product(P_d, AP_d, partial_dot_d, N);
        Finalize_Dot_Product(partial_dot_d, PTAP, N);

        // ############ Observe Coverge condition ########### //
        double RTR_temp, PTAP_temp;
        Get_From_Device_Value(&RTR_temp, RTR);
        Get_From_Device_Value(&PTAP_temp, PTAP);
        R_iter_h[i] = RTR_temp;
        printf("iter %d: RTR = %.4e, PTAP = %.4e, alpha = %.4e\n", i, RTR_temp, PTAP_temp, RTR_temp / PTAP_temp);
        if (RTR_temp < 1e-12) {
            printf("✅ CG finished due to residual drop\n");
            final_iter = i;
            break;
        }
        // ############ Observe Coverge condition ########### //

        // alpha = RTR / PTAP
        GPU_Division<<<1, 1>>>(RTR, PTAP, alpha);
        Get_From_Device_Value(&alpha_h, alpha);

        // X_new = X + alpha * P
        update_X<<<blocksPerGrid, threadsPerBlock>>>(X_d, P_d, alpha_h, N);
        
        // R_new = R - alpha * AP
        update_R<<<blocksPerGrid, threadsPerBlock>>>(Rnew_d, R_d, AP_d, alpha_h, N);
        

        // RTR_new
        Partial_Dot_Product(Rnew_d, Rnew_d, partial_dot_d, N);
        Finalize_Dot_Product(partial_dot_d, RTR_new, N);

        // beta = RTR_new / RTR
        GPU_Division<<<1, 1>>>(RTR_new, RTR, beta);
        Get_From_Device_Value(&beta_h, beta);

        // P_new = R_new + beta * P
        update_P<<<blocksPerGrid, threadsPerBlock>>>(P_d, Rnew_d, beta_h, N);
        // update_P<<<blocksPerGrid, threadsPerBlock>>>(Pnew_d, Rnew_d, P_d, beta_h, N);
        // Device_to_Device(&P_d, &Pnew_d, N);

        // R = R_new
        Device_to_Device(&R_d, &Rnew_d, N);

    }

    FILE *fp = fopen("result_R.txt", "w");
    for (int i = 0; i < final_iter; i++) {
        fprintf(fp, "%e\n", R_iter_h[i]); 
    }
    fclose(fp);


    // Get_From_Device_Value_command(&test_Y, alpha, "alpha");
    // printf("beta= %g\n", beta_h);
    // Get_From_Device(&test_X, &P_d, N);
    // for(int i = 0; i < N; i++) {
    //     printf("%g\n", test_X[i]);
    // }
    printf("total iter: %d\n", final_iter);

    cudaFree(R_d); cudaFree(Rnew_d); cudaFree(P_d);
    cudaFree(Pnew_d); cudaFree(AP_d); cudaFree(AX_d);

    cudaFree(RTR); cudaFree(RTR_new); cudaFree(PTAP);
    cudaFree(alpha); cudaFree(beta);


}

