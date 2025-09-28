#include <iostream>
#include <vector>
#include <random>
#include <omp.h>

int main(int argc, char** argv) {
    int N = (argc > 1 ? std::stoi(argv[1]) : 10000000);

    std::vector<int> v(N);

    // TODO: inicializar vetor v com números inteiros aleatórios
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(0.0f, 1.0f);
    
    for (int i = 0; i < v.size(); i++){
        int valor = dist(rng);
        v[i] = valor;
    }

    long long contador = 0;

    double t0 = omp_get_wtime();

    // TODO: paralelizar contagem de pares com redução
    #pragma omp parallel for reduction(+:contador)
    for(int i = 0; i < N; i++){
        if(v[i] % 2 == 0){
            contador++;
        }
    }

    double t1 = omp_get_wtime();

    std::cout << "Total pares = " << contador << "\n";
    std::cout << "Tempo = " << (t1 - t0) << "s\n";
}