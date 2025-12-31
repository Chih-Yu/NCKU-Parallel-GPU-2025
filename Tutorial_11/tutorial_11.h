/*
gpu.h
Declarations of functions used by gpu.cu
*/

void Allocate_Memory(double **h_a, double **h_b, double **d_a, double** d_b, double** d_c, int N);
void Allocate_GPU_Memory(double **d, int N, const char *variable);
void Allocate_GPU_Memory_int(int **d, int N);
void Allocate_GPU_Memory_Float_value(double **d, const char *variable);
void Free_Memory(double **h_a, double **h_b, double **d_a, double **d_b, double **d_c);
void Send_To_Device(double **d_a, double **h_a, int N);
void Send_To_Device_int(int **d_a, int **h_a, int N);
void Get_From_Device(double **h_a, double **d_a, int N);
void Get_From_Device_Value(double* h_a, double* d_a);
void Get_From_Device_Value_command(double* h_a, double* d_a, const char *variable);
void Device_to_Device(double **d_b, double **d_a, int N);

void Set_GPU_Device(int device);

// void GPU_Vector_Times_Constant(double *a, double C, int N);
void Vector_Times_Constant(double *d_a, double C, int N);

// void GPU_Matrix_Times_Vector(int N, int *row_start, int *col_idx, double *vals, double *vec, double *result); 
void Matrix_Times_Vector(int N, int *row_start, int *col_idx, double *vals, double *vec, double *result); 

void Partial_Dot_Product(double *d_a, double *d_b, double *d_c, const int N);
void Finalize_Dot_Product(double *partial_z, double *final_result, int N);

// void GPU_Division(double *A, double *B, double *result);

void CG_method(double* val_d, int* col_ind_d, int* row_ptr_d, double* X_d, double* b_d, int N, int max_iter);

