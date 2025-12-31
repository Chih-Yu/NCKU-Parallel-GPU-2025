#include <stdio.h>
#include <omp.h>
#include <stdlib.h>
void multiply_matrix_vector(float* a, float* b, float* x, int size);
void cg_method(float* a, float* b, float* x, int size, float* AP, float* P, float* R, float* X, const int N);
void multiply_matrix_const(float* a, float b, const int size);
void add_vector(float* a, float* b, float* x, const int size);
void minus_vector(float* a, float* b, float* x, const int size);
void transverse(float* a, float* b, const int size);
void dot_product(float* a, float* b, const int size);
void dot2_product(float* a, float* b,float* c, float* d, const int size);

float PTAP=0;
float RTR=0;
float Z=0;

int main(){
    int N;
    float* a;
    float* b;
    float* x;
    float dx;

    FILE *file;
    FILE *save;
    file=fopen("matrix.txt","r");
    fscanf(file,"%f",&dx);
    fscanf(file,"%d",&N);

    int size=N*N;
    a=(float*)malloc(size*size*sizeof(float));
    b=(float*)malloc(size*sizeof(float));
    float *P = (float*)malloc(size * sizeof(float));
    float *R = (float*)malloc(size * sizeof(float));
    float *X = (float*)calloc(size , sizeof(float));
    float *AP = (float*)malloc(size * sizeof(float));
    x=(float*)calloc(size,sizeof(float));

    for (int i=0; i<size*size; i++){
        fscanf(file, "%f\t", &a[i]);
    }

    for (int i=0; i<size; i++){
        fscanf(file,"%f\t",&b[i]);
    }
    fclose(file);

    cg_method(a,b,x,size,AP,P,R,X,N);

    save=fopen("result.txt","w");
    for (int i=0; i<N; i++){
        for (int j=0; j<N;j++){
            fprintf(save,"%f\t%f\t%f\n",dx*(j+1),dx*(i+1),x[i*N+j]);
        }
    }
    fclose(save);

    free(AP); free(P); free(R); free(X); free(a); free(b); free(x);
    return 0;
}


void multiply_matrix_vector(float* a, float* b, float* x, const int size){
    #pragma omp for
    for(int i=0; i<size; i++) x[i]=0;
    #pragma omp for
    for (int i=0; i<size; i++){
        for (int j=0; j<size; j++){
            x[i]+=a[i*size+j]*b[j];
        }

    }
}

void multiply_matrix_const(float* a, float b, const int size){
    #pragma omp for
    for (int i=0; i<size; i++){
            a[i]=b*a[i];
    }
}

void add_vector(float* a, float* b, float* x, const int size){
    #pragma omp for
    for (int j=0; j<size; j++){
        x[j]=a[j]+b[j];
    }
}

void dot_product(float* a, float* b, const int size){
    #pragma omp for reduction(+:Z)
    for (int i=0; i<size; i++){
        Z+=a[i]*b[i];
    }
}

void dot2_product(float* a, float* b, float* c, float* d, const int size){
    #pragma omp for reduction(+:PTAP,RTR)
    for (int i=0; i<size; i++){
        PTAP+=a[i]*b[i];
        RTR+=c[i]*d[i];
    }
}

void cg_method(float* a, float* b, float* x, const int size, float* AP, float* P, float* R, float* X,const int N){

    float alpha, beta;

    #pragma omp parallel
    {
        #pragma omp for
        for (int i=0; i<size; i++){
            R[i]=b[i]-X[i];
            P[i]=R[i];
        }
        for (int i=0; i<N; i++){
            multiply_matrix_vector(a,P,AP,size);
            dot2_product(P,AP,R,R,size);
            alpha=RTR/PTAP;
            #pragma omp for
            for (int i=0; i<size; i++){
                x[i]+=alpha*P[i];
                R[i]-=alpha*AP[i];
            }
            dot_product(R,R,size);
            beta=Z/RTR;
            multiply_matrix_const(P,beta,size);
            add_vector(R,P,X,size);
            #pragma omp for
            for (int i = 0; i < size; i++) {
                P[i]=X[i];
            }
         Z=0;
         PTAP=0;
         RTR=0;
        }
    }
}
