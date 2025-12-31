/*****  Question 2   ******/
#include <stdio.h>
#include <omp.h>

float dot_product(float* a, float* b, int N) {
    float sum = 0;
    #pragma omp for;
    for(int i = 0; i < N; i++) {
        sum += a[i]*b[i];
    }
    return sum;
}

int main() {
    float A[100];
    const int N = 100;
    float result;

    for(int i = 0; i < N; i++) {
        A[i] = 1.0;
    }
    #pragma omp parallel 
    {
        result = dot_product(A, A, N);
    }

    print("Result = %g\n", result);
    return 0;
}





/*****  Question 3   ******/
#include <stdio.h>
#include "secret_code.h"

int main() {
    // This code uses the following functions imported 
    // within the secret_codes library
    Init(); // Run one time; 2 seconds each time.
    #pragma omp parallel
    {
        for(int step = 0; step < 1000; step++) {
            Work_A(step); // Run for each step. 5 seconds each time called

            #pragma omp for
            for(int i = 0; i < 100; i++) {
                Work_B(step, i); // Run for each i & each step. 0.1 seconds each time.
            }
        }
    }
    
    Save_Data(); // Run on time, 2 second each time.
}

/*****  Question 5    ******/
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 1000           // Number of spatial grid points
#define NSTEPS 500       // Time steps
#define ALPHA 1.0        // Advection speed
#define L 1.0            // Domain length
#define DT 0.0005        // Time step
#define DX (L / (N - 1)) // Grid spacing
#define C (ALPHA * DT / DX)

int main() {
    double u[N], u_new[N];
    double x;

    // Initial condition: u = 1 for 0.4 < x < 0.6, else 0
    for (int i = 0; i < N; i++) {
        x = i * DX;
        u[i] = (x > 0.4 && x < 0.6) ? 1.0 : 0.0;
    }

    for (int t = 0; t < NSTEPS; t++) {
        // Enforce boundary conditions
        u_new[0] = 0.0;
        u_new[N - 1] = 0.0;

        #pragma omp parallel 
        {
            // FTCS scheme
            #pragma omp for
            for (int i = 1; i < N - 1; i++) {
                u_new[i] = u[i] - 0.5 * C * (u[i + 1] - u[i - 1]);
            }
    
            // Update solution
            #pragma omp for
            for (int i = 0; i < N; i++) {
                u[i] = u_new[i];
            }
        }
    }

    // Output final solution
    for (int i = 0; i < N; i++) {
        x = i * DX;
        printf("%f %f\n", x, u[i]);
    }

    return 0;
}
