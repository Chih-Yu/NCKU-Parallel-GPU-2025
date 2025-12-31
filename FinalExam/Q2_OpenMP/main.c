#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 10000
#define L 1.0
#define DX (L/N)
#define Re 100
#define Pr 0.7
#define U 1.0
#define DT 0.00000025
#define NO_STEPS 400000

float *Temp; // Temperature
float *Temp_new; // New temperature

void Allocate_Memory() {
    Temp = (float*)malloc(N*sizeof(float));
    Temp_new = (float*)malloc(N*sizeof(float));
}

void Free_Memory() {
    free(Temp);
    free(Temp_new);
}

void Init() {
    for (int i = 0; i < N; i++) {
        Temp[i] = 0.0;
        if ((i > 0.1*N) && (i < 0.2*N)) {
            Temp[i] = 1.0;
        }
    }
}

void Save_Results() {
    FILE *pFile;
    pFile = fopen("results.txt", "w");
    for (int i = 0; i < N; i++) {
        float cx = (i+0.5)*DX;
        fprintf(pFile, "%g\t%g\n", cx, Temp[i]);
    }
    fclose(pFile);
}

void Solve() {
        // Take time steps
        for (int step = 0; step < NO_STEPS; step++) {
            float Temp_max = -1000.0;
            int max_cell;

            #pragma omp parallel
            {
                // Compute the new T value in each cell
                #pragma omp for
                for (int i = 0; i < N; i++) {
                    float TL, TC, TR, FL, FR;
                    TC = Temp[i];
                    // Set TL
                    if (i == 0) {
                        TL = TC;
                    } else {
                        TL = Temp[i-1];
                    }
                    // Set TR
                    if (i == (N-1)) {
                        TR = TC;
                    } else {
                        TR = Temp[i+1];
                    } 
                    // Left Flux using Upwind and Central Difference
                    FL = U*TL - (1.0/(Re*Pr))*(TC - TL)/DX;
                    // Right Flux
                    FR = U*TR - (1.0/(Re*Pr))*(TR - TC)/DX;
                    // Update T using Upwind and Central Difference
                    Temp_new[i] = Temp[i] - (DT/DX)*(FR-FL);
                }
    
                // Find the maximum temperature
                // #pragma omp for 
                // for (int i = 0; i < N; i++) {
                //     if (Temp_new[i] > Temp_max) {
                //         Temp_max = Temp_new[i];
                //         max_cell = i;
                //     }
                // }
    
                float local_max = -1000.0;
                int local_max_cell = -1;
    
                #pragma omp for 
                for (int i = 0; i < N; i++) {
                    if (Temp_new[i] > local_max) {
                        local_max = Temp_new[i];
                        local_max_cell = i;
                    }
                }
    
                #pragma omp critical 
                {
                    if (local_max > Temp_max) {
                        Temp_max = local_max;
                        max_cell = local_max_cell;
                    }
                }
    
                // Now update the temperature
                #pragma omp for
                for (int i = 0; i < N; i++) {
                    Temp[i] = Temp_new[i];
                }
            }
    
            // Print out the maximum temperature every 100 steps
            // THIS IS IMPORTANT! Make sure this message appears (EXACTLY ONCE) each 100 steps.
            if (step % 1000 == 0) printf("Maximum temperature in step %d = %g in cell %d\n",step, Temp_max, max_cell);
    }
}

int main() {
    omp_set_num_threads(8);
    Allocate_Memory();
    Init();
    Solve();
    Save_Results();
    Free_Memory();
}

