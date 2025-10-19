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
    MPI_Request reqs[2];

    // Medición del tiempo local
    double t0 = MPI_Wtime();

    // Comunicación asíncrona
    MPI_Isend(&data_send, 1, MPI_INT, next, 0, MPI_COMM_WORLD, &reqs[0]);
    MPI_Irecv(&data_recv, 1, MPI_INT, prev, 0, MPI_COMM_WORLD, &reqs[1]);
    MPI_Waitall(2, reqs, MPI_STATUSES_IGNORE);

    double t1 = MPI_Wtime();
    double local_time = t1 - t0;

    printf("Process %d: received = %d\n", rank, data_recv);

    // Calcular tiempo máximo global entre todos los procesos
    double max_time;
    MPI_Reduce(&local_time, &max_time, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    if (rank == 0)
        printf("Total execution time (max across all processes) = %f seconds\n", max_time);

    MPI_Finalize();
    return 0;
}
