#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int rank, size;
    MPI_Init(&argc, &argv);                 
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);   
    MPI_Comm_size(MPI_COMM_WORLD, &size);   

    int n = 1000000; // Array size
    int *data = NULL;

    // Step 1: Process 0 generates the array
    if (rank == 0) {
        data = (int *)malloc(n * sizeof(int));
        for (int i = 0; i < n; i++)
            data[i] = i + 1; 
    } else {
        data = (int *)malloc(n * sizeof(int));
    }

    MPI_Barrier(MPI_COMM_WORLD); // Synchronization
    double start_time = MPI_Wtime();  

    // Step 2: Broadcast the array
    MPI_Bcast(data, n, MPI_INT, 0, MPI_COMM_WORLD);

    // Step 3: Divide data among processes
    int chunk_size = n / size;
    int start = rank * chunk_size;
    int end = (rank == size - 1) ? n : start + chunk_size;

    // Step 4: Calculate local squares
    long long local_sum = 0;
    for (int i = start; i < end; i++) {
        local_sum += (long long)data[i] * data[i];
    }

    // Step 5: Gather partial sums at process 0
    long long *partial_sums = NULL;
    if (rank == 0)
        partial_sums = (long long *)malloc(size * sizeof(long long));

    MPI_Gather(&local_sum, 1, MPI_LONG_LONG, partial_sums, 1, MPI_LONG_LONG, 0, MPI_COMM_WORLD);

    // Step 6: Reduce to compute global sum
    long long global_sum = 0;
    MPI_Reduce(&local_sum, &global_sum, 1, MPI_LONG_LONG, MPI_SUM, 0, MPI_COMM_WORLD);

    double end_time = MPI_Wtime();

    if (rank == 0) {
        printf("Global sum of squares: %lld\n", global_sum);
        printf("Partial sums per process:\n");
        for (int i = 0; i < size; i++) {
            printf("Process %d: %lld\n", i, partial_sums[i]);
        }
        printf("Total execution time: %f seconds\n", end_time - start_time);
        free(partial_sums);
    }

    free(data);
    MPI_Finalize();
    return 0;
}
