#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int rank, size;
    double start_time, end_time;
    int number;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Iniciar medición de tiempo
    start_time = MPI_Wtime();

    if (rank == 0) {
        number = 10; // número inicial
        MPI_Send(&number, 1, MPI_INT, rank + 1, 0, MPI_COMM_WORLD);
    } 
    else {
        MPI_Recv(&number, 1, MPI_INT, rank - 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        number += 1; // sumar 1 al número recibido

        if (rank < size - 1) {
            MPI_Send(&number, 1, MPI_INT, rank + 1, 0, MPI_COMM_WORLD);
        } 
        else {
            // Solo el último proceso imprime el valor final
            printf("Proceso %d recibió el valor final: %d\n", rank, number);
        }
    }

    // Sincronizar todos los procesos antes de medir tiempo final
    MPI_Barrier(MPI_COMM_WORLD);
    end_time = MPI_Wtime();

    // Solo el proceso 0 imprime el tiempo total
    if (rank == 0) {
        printf("Tiempo total de ejecución: %f segundos\n", end_time - start_time);
    }

    MPI_Finalize();
    return 0;
}
