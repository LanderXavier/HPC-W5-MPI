#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int rank, size;
    double start_time, end_time;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int data_send = rank;
    int data_recv;

    int next = (rank + 1) % size;        // siguiente proceso
    int prev = (rank - 1 + size) % size; // anterior proceso

    // Iniciar medición de tiempo
    start_time = MPI_Wtime();

    printf("Process %d: started. Sending to %d and receiving from %d\n", rank, next, prev);

    // Deadlock intencional: todos envían primero
    MPI_Ssend(&data_send, 1, MPI_INT, next, 0, MPI_COMM_WORLD);
    printf("Process %d: send completed. Now waiting to receive...\n", rank);
    MPI_Recv(&data_recv, 1, MPI_INT, prev, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

    printf("Process %d: finished successfully. Received %d\n", rank, data_recv);

    // Sincronizar todos los procesos antes de medir tiempo final
    MPI_Barrier(MPI_COMM_WORLD);
    end_time = MPI_Wtime();

    // Solo el proceso 0 imprime el tiempo total
    if (rank == 0) {
        printf("Total execution time: %f seconds\n", end_time - start_time);
    }

    MPI_Finalize();
    return 0;
}
