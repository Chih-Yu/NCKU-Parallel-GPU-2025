#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "tutorial_10.h"

#define total_steps 60000 // 1.2 / DT

void Load_Brake_Data(char *FileName, float *h_1, int NX, int NY);

int main(int argc, char *argv[]) {

    float *h_Body, *h_T;
    float *d_Body, *d_T, *d_Tnew;
    int NX = 1070, NY = 1070;
    int N = NX * NY;
    float L = 0.18, H = 0.18; 

    float DX = L / NX;
    float DY = H / NY;


    Set_GPU_Device(1);

    // Allocate memory on both device and host
    Allocate_Memory(&h_Body, &h_T, &d_Body, &d_T, &d_Tnew, N);


    char name[30] = "Brake.csv";
    Load_Brake_Data(name, h_Body, NX, NY);

    for (int i = 0; i < N; i++) {
        if(h_Body[i] == 1) {
            h_T[i] = 300;
        } else {
            h_T[i] = 0;
        }
    }

    Send_To_Device(&d_Body, &h_Body, N);
    Send_To_Device(&d_T, &h_T, N);

    float dt = 0.00002;
    for (int step = 0; step < total_steps; step++) {
        
       call_GPU_function(d_Body, d_T, d_Tnew, NX, NY, L, H, dt, step);

        // update temperture
        Device_to_Device(&d_T, &d_Tnew, N);
    }
    
    Get_From_Device(&h_T, &d_Tnew, N);

    // write
    FILE *fp = fopen("results.txt", "w");
    if (fp == NULL) {
        fprintf(stderr, "Failed to open results.txt\n");
        return 1;
    }

    for (int j = 0; j < NY; j++) {
        for (int i = 0; i < NX; i++) {
            int index = i + j * NX;
            float x = i * DX;
            float y = j * DY;
            fprintf(fp, "%f %f %g %g\n", x, y, h_Body[index], h_T[index]);
        }
    }

    fclose(fp);

    // Free memory
    Free_Memory(&h_Body, &h_T, &d_Body, &d_T, &d_Tnew);

    return 0;
}


void Load_Brake_Data(char *FileName, float *h_1, int NX, int NY) {
    int Arr_IndK;
    int FormatError;
    int iX, iY;
    float ReadValue;
    // Read matrix from .csv file
    // Open the .csv file with read mode
    FILE *file = fopen(FileName, "r");
    if (file == NULL) {
        printf("[!] Unable to open the file!\n");
        return;
    }
    for (Arr_IndK = 0;Arr_IndK < NX*NY;Arr_IndK++) {
        iY = (int)(Arr_IndK / NX);
        iX = (int)(Arr_IndK - iY * NX);
        if (iX == NX-1) {
            FormatError = fscanf(file, "%f\n", &ReadValue);
        } else {
            FormatError = fscanf(file, "%f,", &ReadValue);
        }
        if (!FormatError) {
            printf("[!] Wrong .csv format at Arr_IndK = %d\n", Arr_IndK);
            return;
        }
        h_1[Arr_IndK] = (ReadValue <= 200);
    }
    // Close .csv file
    fclose(file);
    printf("The data is read from %s\n",FileName);
}