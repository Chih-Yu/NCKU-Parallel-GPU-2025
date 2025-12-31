#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "tutorial_11.h"

#define blocksPerGrid 256

void Matrix_Times_Vector_Tester();
void Dot_Product_Tester();

void coo_2_csr(FILE *fp_Kr, int nnz, int max_row, int *row_start, int *element_column, double *element_value) {
    // Allocate COO arrays
    int *coo_row = (int*)malloc(nnz * sizeof(int));
    int *coo_col = (int*)malloc(nnz * sizeof(int));
    double *coo_val = (double*)malloc(nnz * sizeof(double));

    // Read COO values
    for (int i = 0; i < nnz; i++) {
        fscanf(fp_Kr, "%d %d %lf", &coo_row[i], &coo_col[i], &coo_val[i]);
        coo_row[i]--; // Convert to 0-based index
        coo_col[i]--;
    }
    fclose(fp_Kr);

    int N = max_row;

        // Step 1: Count number of entries per row
    for (int i = 0; i < nnz; i++) {
        row_start[coo_row[i] + 1]++;
    }

    // Step 2: Row start (prefix sum)
    for (int i = 0; i < N; i++) {
        row_start[i + 1] += row_start[i];
    }

    // Step 3: Fill CSR column and value
    int *temp_row_start = (int*)malloc((N + 1) * sizeof(int));
    for (int i = 0; i <= N; i++) temp_row_start[i] = row_start[i];

    for (int i = 0; i < nnz; i++) {
        int row = coo_row[i];
        int dest = temp_row_start[row]++;
        element_column[dest] = coo_col[i];
        element_value[dest] = coo_val[i];
    }
    free(temp_row_start);
    free(coo_row);
    free(coo_col);
    free(coo_val);

}

double compute_max_displacement(double* x, int num_points) {
    double max_disp = 0.0f;

    for (int i = 0; i < num_points; ++i) {
        double dx = x[2 * i];
        double dy = x[2 * i + 1];
        double disp = sqrt(dx * dx + dy * dy);

        if (disp > max_disp)
            max_disp = disp;
    }

    return max_disp;
}

int main(int argc, char *argv[]) {
    FILE *fp_Fr = fopen("./Matrix_Stress/Fr_Final.txt", "r");
    double value; int Fr_count = 0;
    while (fscanf(fp_Fr, "%lf", &value) == 1) {
        Fr_count++;
    }
    rewind(fp_Fr);
    double *Fr = (double*)malloc(Fr_count * sizeof(double));
    for (int i = 0; i < Fr_count; i++) {
        fscanf(fp_Fr, "%lf", &Fr[i]);
    }
    fclose(fp_Fr);
    printf("%d \n", Fr_count);
    
    FILE *fp_Kr = fopen("./Matrix_Stress/Kr_Final.txt", "r");

    //count number of non-zero elements and max row index
    int row, col;
    double val;
    int nnz = 0; // number of non-zero elements
    int max_row = 0;
    while (fscanf(fp_Kr, "%d %d %lf", &row, &col, &val) == 3) {
        if (row > max_row) max_row = row;
        nnz++;
    }
    rewind(fp_Kr);

    // CSR arrays
    int *row_start = (int*)calloc(max_row + 1, sizeof(int));
    int *element_column = (int*)malloc(nnz * sizeof(int));
    double *element_value = (double*)malloc(nnz * sizeof(double));

    coo_2_csr(fp_Kr, nnz, max_row, row_start, element_column, element_value);

    double *X_h = (double*)malloc(Fr_count * sizeof(double));
    for(int i = 0; i < Fr_count; i++) {X_h[i] = 0;}
    
    double *X_d;
    Allocate_GPU_Memory(&X_d, Fr_count, "Vector X");
    double *Fr_d;
    Allocate_GPU_Memory(&Fr_d, Fr_count, "Vector Fr");
    int *row_start_d;
    Allocate_GPU_Memory_int(&row_start_d, max_row);
    int *element_column_d;
    Allocate_GPU_Memory_int(&element_column_d, nnz);
    double *element_value_d;
    Allocate_GPU_Memory(&element_value_d, nnz, "element_value_G");

    Send_To_Device(&X_d, &X_h, Fr_count);
    Send_To_Device(&Fr_d, &Fr, Fr_count);
    Send_To_Device(&element_value_d, &element_value, nnz);
    Send_To_Device_int(&row_start_d, &row_start, max_row);
    Send_To_Device_int(&element_column_d, &element_column, nnz);


    int iter = 10000;
    // CG method
    CG_method(element_value_d, element_column_d, row_start_d, X_d, Fr_d, Fr_count, iter);
    Get_From_Device(&X_h, &X_d, Fr_count);
    
    FILE *fp = fopen("result_x.txt", "w");

    for (int i = 0; i < Fr_count; i++) {
        fprintf(fp, "%lf\n", X_h[i]); 
    }
    fclose(fp);
    printf("資料已成功寫入 result_x.txt\n");


    int index = 0;
    double *result_x = (double*)malloc(Fr_count * sizeof(double));
    FILE *fp_resultx = fopen("./result_x.txt", "r");
    while (index < Fr_count && fscanf(fp_resultx, "%lf", &result_x[index]) == 1) {
        index++;
    }
    fclose(fp_resultx);

    int num_points = 13940;
    double max_displacement = compute_max_displacement(result_x, num_points);
    printf("max_displacement = %g \n", max_displacement);

    //############## tester ###############//
    // Dot_Product_Tester();


    // Clean up
    free(row_start);
    free(element_column);
    free(element_value);
    free(X_h); free(Fr); free(result_x);

    return 0;
}

void Matrix_Times_Vector_Tester() {
    int N = 4;
    int nnz = 10;
    int row_start[] = {0, 2, 5, 8, 10};
    int* row_start_h = row_start;
    int element_column[] = {0,1, 0,1,2, 1,2,3, 2,3};
    int* element_column_h = element_column;
    double element_value[] = {10,-1, -1,10,-1, -1,10,-1, -1,10};
    double* element_value_h = element_value;
    double V[] = {0.5, 0.5, 0.5, 0.5};
    double* h_V = V; 
    double* result_h;
    result_h = (double*)malloc(N * sizeof(double));
    for(int i = 0; i<N ; i++){ result_h[i] = 0.0f;}

    double *v_G;
    Allocate_GPU_Memory(&v_G, N, "v_G");
    int *row_start_G;
    Allocate_GPU_Memory_int(&row_start_G, N+1);
    int *element_column_G;
    Allocate_GPU_Memory_int(&element_column_G, nnz);
    double *element_value_G;
    Allocate_GPU_Memory(&element_value_G, nnz, "element_value_G");
    double *result_G;
    Allocate_GPU_Memory(&result_G, N, "result_G");

    Send_To_Device(&v_G, &h_V, N);
    Send_To_Device_int(&row_start_G, &row_start_h, N+1);
    Send_To_Device_int(&element_column_G, &element_column_h, nnz);
    Send_To_Device(&element_value_G, &element_value_h, nnz);

    Matrix_Times_Vector(N, row_start_G, element_column_G, element_value_G, v_G, result_G);

    Get_From_Device(&result_h, &result_G, N);

    for(int i = 0; i < N; i++) {
        printf("%g\n", result_h[i]);
    }

}

void Dot_Product_Tester() {
    int N = 100;

    double *v1 = (double*)malloc(N * sizeof(double));
    double *v1_times = (double*)malloc(N * sizeof(double));
    double *v2 = (double*)malloc(N * sizeof(double));

    for(int i = 0; i < N; i++) {
        v1[i] = 2;
        v2[i] = 1;
    }
    double *v1_d;
    Allocate_GPU_Memory(&v1_d, N, "v1_d");
    double *v2_d;
    Allocate_GPU_Memory(&v2_d, N, "v2_d");
    double *partial_dot_d;
    Allocate_GPU_Memory(&partial_dot_d, N, "partial_dot_d");
    double *final_dot_d;
    Allocate_GPU_Memory_Float_value(&final_dot_d, "partial_dot_d");
    Send_To_Device(&v1_d, &v1, N);
    Send_To_Device(&v2_d, &v2, N);

    Vector_Times_Constant(v1_d, 3, N);
    Get_From_Device(&v1_times, &v1_d, N);

    Partial_Dot_Product(v1_d, v2_d, partial_dot_d, N);
    // Finalize_Dot_Product(partial_dot_d, final_dot_d, blocksPerGrid);
    Finalize_Dot_Product(partial_dot_d, final_dot_d, N);

    double result = 0;
    Get_From_Device_Value_command(&result, final_dot_d, "final_dot_d");

    printf("Dot Product Result = %f\n", result);
    // for(int i = 0; i < N; i++) {
    //     printf("%g ", v1_times[i]);
    // }

}