#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int data_send = rank;
    int data_recv;

    int next = (rank + 1) % size;
    int prev = (rank - 1 + size) % size;

    // Medición del tiempo
    double t0 = MPI_Wtime();

    printf("Process %d: started. Next=%d Prev=%d\n", rank, next, prev);

    if (rank % 2 == 0) {
        MPI_Ssend(&data_send, 1, MPI_INT, next, 0, MPI_COMM_WORLD);
        MPI_Recv(&data_recv, 1, MPI_INT, prev, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    } else {
        MPI_Recv(&data_recv, 1, MPI_INT, prev, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Ssend(&data_send, 1, MPI_INT, next, 0, MPI_COMM_WORLD);
    }

    double t1 = MPI_Wtime();  // tiempo final

    printf("Process %d finished successfully. Received = %d\n", rank, data_recv);

    // Solo P0 imprime el tiempo total
    if (rank == 0)
        printf("Total execution time = %f seconds\n", t1 - t0);

    MPI_Finalize();
    return 0;
}
