#include <mpi.h>
#include <omp.h>
#include <iostream>
#include <vector>
#include <cstdlib>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N = 1024;
    std::vector<int> A;
    if (rank == 0) {
        A.resize(N*N);
        for (int i = 0; i < N*N; i++) A[i] = rand() % 10;
    }

    // TODO: MPI_Scatter blocos de linhas
    int linhas_por_proc = N / size;
    std::vector<int> local (linhas_por_proc * N);

    MPI_Scatter(
        A.data(),                 // buffer de envio (apenas significativo no rank 0)
        linhas_por_proc * N,      // elementos enviados para CADA processo
        MPI_INT,                  // tipo dos elementos
        local.data(),             // buffer de recepção (todos os ranks)
        linhas_por_proc * N,      // elementos recebidos por processo
        MPI_INT,                  // tipo dos elementos
        0,                        // root (rank que envia)
        MPI_COMM_WORLD            // comunicador
    );

    // TODO: soma parcial local com OpenMP
    // Paraleliza a soma dentro do nó com OpenMP:
    // - Cada thread percorre um pedaço do vetor "local"
    // - reduction(+:soma_local) evita condição de corrida (cada thread tem acumulador próprio)
    long long soma_local;
    #pragma omp parallel for reduction(+:soma_local)
    for (int i = 0; i < linhas_por_proc * N; i++) {
        soma_local += local[i];
    }

    // TODO: MPI_Reduce para combinar resultados
    // Reduz (soma) todas as somas locais em "soma_total" no rank 0
    long long soma_total = 0;
    MPI_Reduce(
        &soma_local,              // dado local
        &soma_total,              // resultado no root
        1,                        // quantidade
        MPI_LONG_LONG,            // tipo do dado
        MPI_SUM,                  // operação de redução
        0,                        // root
        MPI_COMM_WORLD
    );

    if (rank == 0) {
        std::cout << "Soma total = " << soma_total << std::endl;
    }

    MPI_Finalize();
}