float RTR, RTR_new, PTAP, step, alpha, beta;
omp_set_num_threads(8);
#pragma omp parallel
{
    Matrix_Vector_Multiply(A, x, Ax,, N, N,, tid);
    Vctor_Sub(R, B ,Ax, N, tid);
    Vector_Copy(P, R, N, tid);

    for(step = 0 ; step < N; step++)
    {
        #pragma omp single
        {
            RTR = 0;
            PTAP = 0;
            RTR_new = 0;
        }
        Matrix_Vector_Multiply(A, P, AP, N, N, tid);
        Double_Vector_Multiply(P, AP, PAP, R, R, R_SQUARED, N, tid);

        #pragma omp for reduction(+:RTR) reduction(+:PTAP)
        for(int row = 0; row < N; row++)
        {
            RTR += R_SQUARED[row];
            PTAP += PAP[row];
        }
        alpha = RTR / PTAP; 
        Vector_Update(x, x, P, alpha, N, tid);
        Vector_Update(R, R, AP, -alpha, N, tid);
        Vector_Multiply(R, R, R_SQUARED, N, tid);
        #pragma omp for reduction(+:RTR_new)
        for(int row = 0; row < N; row++)
        {
            RTR_new += R_SQUARED[row];
        }
        beta = RTR_new / RTR;
        Vector_Update(P, R, P, beta, N, tid);
    }
}