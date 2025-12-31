#include <stdio.h>
#include <stdlib.h>
#include "tutorial_9.h"

#define a0 18.8e-6   // Steel
#define a1 165e-6  // Silver

int main(int argc, char *argv[]) {

    float *h_Body, *h_T;
    float *d_Body, *d_T, *d_Tnew;
    int NX = 100, NY = 100;
    int N = NX * NY;
    float L = 1, H = 0.5; 
    float width = 0.25;

    float DX = L / NX;
    float DY = H / NY;

    Set_GPU_Device(1);

    // Allocate memory on both device and host
    Allocate_Memory(&h_Body, &h_T, &d_Body, &d_T, &d_Tnew, N);
    // float *h_Body = (float*)malloc(N * sizeof(float));
    // float *h_T = (float*)malloc(N * sizeof(float));
    // float *h_Tnew = (float*)malloc(N * sizeof(float));

    for (int j = 0; j < NY; j++) {
        for(int i = 0; i < NX; i++) {
            int index = i + j * NX;
            float cx = i * DX;
            float cy = j * DY;
            h_Body[index] = 0;
            h_T[index] = 1.0;

            // down left hole
            if((cx > 0.125) && (cx < 0.125 + width) && (cy > 0.05) && (cy < 0.05 + width)) {
                h_Body[index] = 1;
                h_T[index] = 1.0;
            } 

            // up right hole
            if((cx > 0.675) && (cx < 0.675 + width) && (cy > 0.2) && (cy < 0.2 + width)) {
                h_Body[index] = 1;
                h_T[index] = 1.0;
            } 
        }
        
    }

    Send_To_Device(&d_Body, &h_Body, N);
    Send_To_Device(&d_T, &h_T, N);

    float dt = 0.02;
    for (int step = 0; step < 400; step++) {
       call_GPU_function(d_Body, d_T, d_Tnew, NX, NY, L, H, dt);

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