#include <iostream>
#include <vector>
#include <omp.h>

int main() {
    int N = 20;
    std::vector<int> a(N), p(N);

    for (int i = 0; i < N; i++) a[i] = 1;

    // Versão com dependência
    p[0] = a[0];
    for (int i = 1; i < N; i++) {
        p[i] = p[i-1] + a[i];  // depende do anterior
    }

    // TODO: versão reformulada paralelizável
    // dica: perceba que o resultado é uma progressão
    #pragma omp parallel for
    for (int i = 1; i < N; i++) {
        p[i] = i + a[i];  // depende do anterior
    }

    for (int i = 0; i < N; i++) std::cout << p[i] << " ";
}