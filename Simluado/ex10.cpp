// q10_hibrido_dot.cpp
#include <mpi.h>
#include <omp.h>
#include <iostream>
#include <vector>
#include <cstdlib>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 1;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N = (argc > 1 ? std::atoi(argv[1]) : (1 << 20));
    std::vector<float> v, w;
    if (rank == 0) {
        v.assign(N, 1.0f);
        w.assign(N, 2.0f);
    }

    int chunk = N / size; // esqueleto simples (N múltiplo de size)
    std::vector<float> vl(chunk), wl(chunk);

    //TODO: implementar o MPI_scatter para o vetor v
    MPI_Scatter(
        v.data(),                 // buffer de envio (apenas significativo no rank 0)
        chunk,      // elementos enviados para CADA processo
        MPI_FLOAT,                  // tipo dos elementos
        vl.data(),             // buffer de recepção (todos os ranks)
        chunk,      // elementos recebidos por processo
        MPI_FLOAT,                  // tipo dos elementos
        0,                        // root (rank que envia)
        MPI_COMM_WORLD            // comunicador
    );

    //TODO: implementar o MPI_scatter para o vetor w
    MPI_Scatter(
        w.data(),                 // buffer de envio (apenas significativo no rank 0)
        chunk,      // elementos enviados para CADA processo
        MPI_FLOAT,                  // tipo dos elementos
        wl.data(),             // buffer de recepção (todos os ranks)
        chunk,      // elementos recebidos por processo
        MPI_FLOAT,                  // tipo dos elementos
        0,                        // root (rank que envia)
        MPI_COMM_WORLD            // comunicador
    );

    double soma_local = 0.0;

    // TODO: paralelizar com OpenMP  e calcular soma_local 
    #pragma omp parallel for reduction(+:soma_local)
    for(int i = 0; i < chunk; i++){
        soma_local += ((double)vl[i] *(double)wl[i]);
    }

    double soma_total = 0.0;
    // TODO implementar MPI_Reduce 
    MPI_Reduce(
        &soma_local,              // dado local
        &soma_total,              // resultado no root
        1,                        // quantidade
        MPI_DOUBLE,               // tipo do dado
        MPI_SUM,                  // operação de redução
        0,                        // root
        MPI_COMM_WORLD
    );

    if (rank == 0) {
        std::cout << "dot = " << soma_total << "\n";
    }

    MPI_Finalize();
    return 0;
}