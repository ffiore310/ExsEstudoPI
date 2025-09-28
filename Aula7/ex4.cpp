#include <mpi.h>
#include <iostream>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N = 16;
    std::vector<int> dados;
    if (rank == 0) {
        dados.resize(N);
        for (int i = 0; i < N; i++) dados[i] = i+1;
    }

    int tam_local = N / size;
    std::vector<int> local(tam_local);

    // TODO: usar MPI_Scatter para enviar partes do vetor
    MPI_Scatter(dados.data(), tam_local, MPI_INT, local.data(), tam_local, MPI_INT, 0, MPI_COMM_WORLD);

    int soma_local = 0;
    // TODO: calcular soma local
    for(int i = 0; i < local.size(); i++){
        soma_local += local[i];
    }

    std::vector<int> somas;
    if (rank == 0) somas.resize(size);

    // TODO: usar MPI_Gather para enviar resultados locais ao rank 0
    MPI_Gather(&soma_local, 1, MPI_INT, somas.data(), 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        int soma_total = 0;
        // TODO: acumular somas e imprimir resultado final
        for (int src = 0; src < somas.size(); src++) {
            soma_total += somas[src];
        }
        std::cout << "Soma total = " << soma_total << "\n";
    }

    MPI_Finalize();
}