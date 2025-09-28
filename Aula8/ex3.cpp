#include <mpi.h>
#include <omp.h>
#include <iostream>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N = 1<<20;
    std::vector<float> v, w;
    if (rank == 0) {
        v.resize(N, 1.0f);
        w.resize(N, 2.0f);
    }

    int pedaco = N/size;
    std::vector<float> v_quebrado (pedaco);
    std::vector<float> w_quebrado (pedaco);

    // TODO: Scatter pedaços dos vetores
    MPI_Scatter(
        v.data(),                 // buffer de envio (apenas significativo no rank 0)
        pedaco,      // elementos enviados para CADA processo
        MPI_FLOAT,                  // tipo dos elementos
        v_quebrado.data(),             // buffer de recepção (todos os ranks)
        pedaco,      // elementos recebidos por processo
        MPI_FLOAT,                  // tipo dos elementos
        0,                        // root (rank que envia)
        MPI_COMM_WORLD            // comunicador
    );
    MPI_Scatter(
        w.data(),                 // buffer de envio (apenas significativo no rank 0)
        pedaco,      // elementos enviados para CADA processo
        MPI_FLOAT,                  // tipo dos elementos
        w_quebrado.data(),             // buffer de recepção (todos os ranks)
        pedaco,      // elementos recebidos por processo
        MPI_FLOAT,                  // tipo dos elementos
        0,                        // root (rank que envia)
        MPI_COMM_WORLD            // comunicador
    );

    // TODO: produto parcial com OpenMP
    double produto_quebrado = 0.0;
    #pragma omp parallel for reduction(+:produto_quebrado)
    for(int i = 0; i < pedaco; i++){
        produto_quebrado += ((double)v_quebrado[i] *(double)w_quebrado[i]);
    }

    // TODO: MPI_Reduce para juntar resultados
    double produto_vetorial = 0.0;
    MPI_Reduce(
        &produto_quebrado,              // dado local
        &produto_vetorial,              // resultado no root
        1,                        // quantidade
        MPI_DOUBLE,            // tipo do dado
        MPI_SUM,                  // operação de redução
        0,                        // root
        MPI_COMM_WORLD
    );

    if (rank == 0) {
        std::cout << "Produto Escalar = " << produto_vetorial << std::endl;
    }

    MPI_Finalize();
}