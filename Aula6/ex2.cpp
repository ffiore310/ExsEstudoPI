#include <iostream>
#include <vector>
#include <random>
#include <omp.h>

int main() {
    int N = 1000000;
    std::vector<float> v(N);

    std::mt19937 rng(123);
    std::uniform_real_distribution<> dist(0.0, 1.0);
    for (int i = 0; i < N; i++) v[i] = 3.0;

    double soma = 0.0;

    // TODO: versão ingênua paralelizada sem redução (vai dar erro numérico)
    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        soma += v[i];
    }

    // TODO: versão corrigida usando reduction
    // #pragma omp parallel for reduction(+:soma)
    // for (int i = 0; i < N; i++) {
    //     soma += v[i];
    // }

    double media = soma / N;
    std::cout << "Media = " << media << "\n";
}