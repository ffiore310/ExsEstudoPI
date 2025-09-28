// q07.cpp
#include <iostream>
#include <vector>
#include <chrono>

int main(int argc, char** argv) {
    int N = (argc > 1 ? std::atoi(argv[1]) : 1000000);
    int Bsize = (argc > 2 ? std::atoi(argv[2]) : 32768); // ajuste pensando na L2

    std::vector<float> A(N, 1.1f), B(N, 2.2f), C_naive(N, 0.0f), C_tile(N, 0.0f);

    // ===== Versão ingênua =====
    std::chrono::high_resolution_clock::time_point t0 = std::chrono::high_resolution_clock::now();
    // TODO: percorrer i=0..N-1 e preencher C_naive[i] = A[i] * B[i]
    for(int i = 0; i < N; i++){
       C_naive[i] = A[i]*B[i];
    }
    std::chrono::high_resolution_clock::time_point t1 = std::chrono::high_resolution_clock::now();

    // ===== Versão com tiling =====
    std::chrono::high_resolution_clock::time_point t2 = std::chrono::high_resolution_clock::now();
    for(int b = 0; b < N; b+=Bsize){

        int final_do_bloco = std::min(b+Bsize, N);

        for(int bb = b; bb<final_do_bloco; bb++){
            C_tile[bb] += A[bb]*B[bb];
        }
    }

    // TODO: laço de blocos
    std::chrono::high_resolution_clock::time_point t3 = std::chrono::high_resolution_clock::now();

    double naive_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    double tile_ms  = std::chrono::duration<double, std::milli>(t3 - t2).count();

    // Validação simples
    int erros = 0;
    for (int i = 0; i < N; i++) {
        if (C_naive[i] != C_tile[i]) { erros++; break; }
    }

    std::cout << "N=" << N << " Bsize=" << Bsize
            << " naive_ms=" << naive_ms
            << " tile_ms="  << tile_ms
            << " ok=" << (erros == 0) << "\n";
    return 0;
}