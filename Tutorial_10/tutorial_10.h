/*
gpu.h
Declarations of functions used by gpu.cu
*/

void Allocate_Memory(float **h_a, float **h_b, float **d_a, float** d_b, float** d_c, int N);
void Free_Memory(float **h_a, float **h_b, float **d_a, float **d_b, float **d_c);
void Send_To_Device(float **d_a, float **h_a, int N);
void Get_From_Device(float **h_b, float **d_a, int N);
void Device_to_Device(float **d_b, float **d_a, int N);

void Set_GPU_Device(int device);

void compute_temperature(float *d_Body, float *d_T, float *d_Tnew, int NX, int NY, float L, float H, float DT, int step);
void call_GPU_function(float *d_Body, float *d_T, float *d_Tnew, int NX, int NY, float L, float H, float DT, int step);