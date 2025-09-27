#include <vector>
#include <random>
#include <iostream>
using namespace std;

// =========================================
// Função para gerar um vetor com valores aleatórios
// =========================================
vector<double> gerar_leituras(size_t tamanho) {
    // TODO: Criar um vetor de tamanho `tamanho`
    // TODO: Criar gerador de números aleatórios com seed fixa (ex: 42)
    // TODO: Definir distribuição entre 12.0 e 189.98
    // TODO: Preencher o vetor com números aleatórios

    vector<double> v;
    // Cria motor com seed fixa (42)
    mt19937 rng(42);

    uniform_real_distribution<double> dist(12.0, 189.98);

    for(int i = 0; i < tamanho; i++){
        v.push_back(dist(rng));
    }

    return v; // Substitua pelo vetor preenchido
}

int main(){
    const int N = 10;
    vector<double> leituras = gerar_leituras(N);

    cout << "Leituras geradas:" << endl;
    for (size_t i = 0; i < leituras.size(); i++) {
        cout << i << ": " << leituras[i] << endl;
    }
    return 0;
}