#include <mpi.h>
#include <stdio.h>

#define V 4
#define INF 99999

void imprimirMatriz(int matriz[V][V]) {
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (matriz[i][j] == INF)
                printf("INF ");
            else
                printf("%3d ", matriz[i][j]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {

    int rank, size;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int matriz[V][V] = {
        {0, 3, INF, 7},
        {8, 0, 2, INF},
        {5, INF, 0, 1},
        {2, INF, INF, 0}
    };

    int fila_k[V];

    for (int k = 0; k < V; k++) {

        int owner = k % size;

        if (rank == owner) {
            for (int j = 0; j < V; j++) {
                fila_k[j] = matriz[k][j];
            }
        }

        MPI_Bcast(fila_k, V, MPI_INT, owner, MPI_COMM_WORLD);

        for (int i = rank; i < V; i += size) {

            for (int j = 0; j < V; j++) {

                if (matriz[i][k] != INF &&
                    fila_k[j] != INF &&
                    matriz[i][k] + fila_k[j] < matriz[i][j]) {

                    matriz[i][j] = matriz[i][k] + fila_k[j];
                }
            }
        }

        for (int i = 0; i < V; i++) {
            MPI_Bcast(matriz[i], V, MPI_INT, i % size, MPI_COMM_WORLD);
        }
    }

    if (rank == 0) {
        printf("\nResultado final:\n\n");
        imprimirMatriz(matriz);
    }

    MPI_Finalize();
    return 0;
}