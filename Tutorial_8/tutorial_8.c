#include <stdio.h>
#include <stdlib.h>
#include "tutorial_8.h"

#define a0 18.8e-6   // Steel
#define a1 165e-6  // Silver

void compute_new_temperature(float *h_Body, float *h_T, float *h_Tnew, 
int NX, int NY, float L, float H, float DT) {

    float DX = L / NX;
    float DY = H / NY;

    int N = NX * NY;

    for(int i = 0; i < N; i++) {
        // int ycell=(int)i/NY;
        // int xcell=i-ycell*NX;
        int ycell = i / NX;
        int xcell = i % NX;

        float TL, TR, TD, TU;
        float aL, aR, aD, aU;

        float TC = h_T[i];
        float ac = (h_Body[i] == 0) * a0 + (h_Body[i] == 1) * a1;

        // right edge
        if(xcell == (NX - 1)) {
            TR = 1000;
            aR = (h_Body[i] == 0) * a0 + (h_Body[i] == 1) * a1;
        } else {
            TR = h_T[i + 1];
            aR = (h_Body[i + 1] == 0) * a0 + (h_Body[i + 1] == 1) * a1;
        }

        // left edge
        if(xcell == 0) {
            TL = 300;
            aL = (h_Body[i] == 0) * a0 + (h_Body[i] == 1) * a1;
        } else {
            TL = h_T[i - 1];
            aL = (h_Body[i - 1] == 0) * a0 + (h_Body[i - 1] == 1) * a1;
        }

        // top edge
        if(ycell == (NY - 1)) {
            TU = h_T[i];
            aU = (h_Body[i] == 0) * a0 + (h_Body[i] == 1) * a1;
        } else {
            TU = h_T[i + NX];
            aU = (h_Body[i + NX] == 0) * a0 + (h_Body[i + NX] == 1) * a1;
        }

        // down edge
        if(ycell == 0) {
            TD = h_T[i];
            aD = (h_Body[i] == 0) * a0 + (h_Body[i] == 1) * a1;
        } else {
            TD = h_T[i - NX];
            aD = (h_Body[i - NX] == 0) * a0 + (h_Body[i - NX] == 1) * a1;
        }

        h_Tnew[i] = h_T[i] 
        + (2.0 / ((1.0 / ac) + (1.0 / aR))) * (DT / (DX * DX)) * (TR - TC)
        - (2.0 / ((1.0 / ac) + (1.0 / aL))) * (DT / (DX * DX)) * (TC - TL)
        + (2.0 / ((1.0 / ac) + (1.0 / aU))) * (DT / (DY * DY)) * (TU - TC)
        - (2.0 / ((1.0 / ac) + (1.0 / aD))) * (DT / (DY * DY)) * (TC - TD);

    }

}

int main(int argc, char *argv[]) {

    // float *h_Body, *h_T;
    // float *d_Body, *d_T, *d_Tnew;
    int NX = 100, NY = 100;
    int N = NX * NY;
    float L = 1, H = 0.5; 
    float width = 0.25;

    float DX = L / NX;
    float DY = H / NY;

    // Allocate memory on both device and host
    // Allocate_Memory(&h_Body, &h_T, &d_Body, &d_T, &d_Tnew, N);
    float *h_Body = (float*)malloc(N * sizeof(float));
    float *h_T = (float*)malloc(N * sizeof(float));
    float *h_Tnew = (float*)malloc(N * sizeof(float));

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

    float dt = 0.02;
    for (int step = 0; step < 400; step++) {
        compute_new_temperature(h_Body, h_T, h_Tnew, NX, NY, L, H, dt);

        // Swap pointers
        float *tmp = h_T;
        h_T = h_Tnew;
        h_Tnew = tmp;
    }

    // Send_To_Device(&h_Body, &d_Body, N);
    // Send_To_Device(&h_T, &d_T, N);
    
    // // update temperture
    // Device_to_Device(&d_Tnew, &d_T, N);

    // Get_From_Device(&d_Tnew, &h_T, N);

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
    // Free_Memory(&h_Body, &h_T, &d_Body, &d_T);
    free(h_Tnew); free(h_Body); free(h_T);

    return 0;
}