#include <stdio.h>
#include <stdlib.h>
#include<omp.h>

void generate_matrix(float* a, float* b, int N);


int main(){
    float dx;
    printf("dx,dy: ");
    scanf("%f",&dx);
    int N=(int)(1.0/dx+0.00001)-1;
    int size= N*N;
    float* a;
    float* b;
    a=(float*)calloc(N*N*N*N,sizeof(float));
    b=(float*)calloc(N*N,sizeof(float));
    generate_matrix(a,b,N);
    FILE *file;
    file=fopen("matrix.txt","w");
    fprintf(file,"%f\t",dx);
    fprintf(file,"%d\n",N);
    for (int i=0;i<size; i++){
        for (int j=0; j<size;j++){
        fprintf(file,"%d\t",(int)a[i*size+j]);
        }
    fprintf(file,"\n");
    }

    for(int i=0; i<size; i++){
        fprintf(file,"%d\t",(int)b[i]);
    }
    fprintf(file,"\n");
    fclose(file);
    free(a); free(b);
    return 0;
    
}

void generate_matrix(float* a, float* b, int N) {
    #pragma omp parallel
    {
        #pragma omp for
        for (int i = 0; i < N * N; i++) {
            a[i * (N * N) + i] = 4;

            if ((i + 1) % N != 0)
                a[i * (N * N) + (i + 1)] = -1;

            if (i % N != 0)
                a[i * (N * N) + (i - 1)] = -1;

            if (i + N < N * N)
                a[i * (N * N) + (i + N)] = -1;

            if (i - N >= 0)
                a[i * (N * N) + (i - N)] = -1;
        }
        #pragma omp for
        for (int i=0; i<N; i++) {
            b[(i+1)*N-1]=1;
        }
    }
}
