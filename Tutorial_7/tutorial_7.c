#include <stdio.h>
#include "tutorial_7.h"

int main(int argc, char *argv[]) {

    float *h_Body, *h_T;
    float *d_Body, *d_T, *d_Tnew;
    int NX = 100, NY = 100;
    int N = NX * NY;
    float L = 1, H = 0.5; 

    // Allocate memory on both device and host
    Allocate_Memory(&h_Body, &h_T, &d_Body, &d_T, &d_Tnew, N);


    for (int i = 0; i < N; i++) {
        int ix = i % NX;
        int iy = i / NX;
        
        float x = ix * 1.0 / NX;  // dx = 1.0 / NX = 0.01
        float y = iy * 0.5 / NY;  // dy = 0.5 / NY = 0.005

        if (x >= 0.125 && x <= 0.375 && y >= 0.45 && y <= 0.5) {
            h_Body[i] = 0;
        }
        
        if (x >= 0.625 && x <= 0.875 && y >= 0.2 && y <= 0.45) {
            h_Body[i] = 1;
        }

        if (x >= 0.125 && x <= 0.375 && y >= 0.05 && y <= 0.3) {
            h_Body[i] = 1;
        }
    }

    // initial values of h_T 
    for (int i = 0; i < N; i++) {
        h_T[i] = -1;
    }

    Send_To_Device(&h_Body, &d_Body, N);
    Send_To_Device(&h_T, &d_T, N);
    
    // update temperture
    Device_to_Device(&d_Tnew, &d_T, N);

    for (int i = 0; i < N; i++) {
        h_T[i] = 0;
    }
    Get_From_Device(&d_Tnew, &h_T, N);

    
    // write
    FILE *fp = fopen("results.txt", "w");
    if (fp == NULL) {
        fprintf(stderr, "Failed to open results.txt\n");
        return 1;
    }

    for (int i = 0; i < N; i++) {
        int ix = i % NX;
        int iy = i / NX;

        float x = ix * L / NX;
        float y = iy * H / NY;

        fprintf(fp, "%f %f %g %g\n", x, y, h_Body[i], h_T[i]);
    }

    fclose(fp);

    // Free memory
    Free_Memory(&h_Body, &h_T, &d_Body, &d_T);

    return 0;
}