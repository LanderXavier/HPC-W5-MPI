#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int n = 11000; // Tamaño de la matriz (n x n)
    double *A = NULL, *B = NULL, *C = NULL;

    if (rank == 0) {
        // Generar matrices A y B
        A = (double*)malloc(n*n*sizeof(double));
        B = (double*)malloc(n*n*sizeof(double));
        C = (double*)malloc(n*n*sizeof(double));
        for (int i = 0; i < n*n; i++) {
            A[i] = drand48(); // números aleatorios
            B[i] = drand48();
        }
    } else {
        B = (double*)malloc(n*n*sizeof(double));
    }

    MPI_Bcast(B, n*n, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    int rows_per_proc = n / size;
    int start_row = rank * rows_per_proc;
    int end_row = (rank == size - 1) ? n : start_row + rows_per_proc;

    double *local_C = (double*)malloc(rows_per_proc * n * sizeof(double));

    MPI_Barrier(MPI_COMM_WORLD);
    double t_start = MPI_Wtime();

    // Multiplicación local
    for (int i = start_row; i < end_row; i++) {
        for (int j = 0; j < n; j++) {
            double sum = 0.0;
            for (int k = 0; k < n; k++)
                sum += A ? A[i*n + k] * B[k*n + j] : 0; // A es NULL en otros procesos
            local_C[(i - start_row)*n + j] = sum;
        }
    }

    // Recolectar resultados
    MPI_Gather(local_C, rows_per_proc*n, MPI_DOUBLE, C, rows_per_proc*n, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    double t_end = MPI_Wtime();

    if (rank == 0) {
        printf("Matrix multiplication completed with %d processes.\n", size);
        printf("Execution time: %f seconds\n", t_end - t_start);
        free(A); free(C);
    }

    free(B);
    free(local_C);
    MPI_Finalize();
    return 0;
}
