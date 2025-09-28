// LEMBRAR: AS FUNCOES NORMALMENTE RETORNAM O INDICE ONDE O NUMERO FOI ENCONTRADO. EU MUDEI PARA QUE RETORNASSE AS TENTATIVAS

#include <vector>
#include <random>
#include <iostream>
#include <chrono>
using namespace std;

// ---------------------------------------------------------
// Função: busca_linear
// Objetivo: procurar o valor 'alvo' de forma sequencial
// Estratégia: percorre o vetor do início ao fim (índices 0..N-1)
// ---------------------------------------------------------
int busca_linear(const vector<int>& v, int alvo){
    for(int i = 0; i < v.size(); i++){
        if(v[i] == alvo){
            // cout << "Tentativas realizadas: " << i << endl;
            return i;
        }
    }
    return 0;
}

// ---------------------------------------------------------
// Função: busca_aleatoria
// Objetivo: procurar o valor 'alvo' de forma aleatória
// Estratégia: sorteia índices ao acaso até achar o alvo
// ou até atingir o limite de tentativas (maxTentativas).
int busca_aleatoria(const vector<int>& v, int alvo, unsigned long long maxTentativas){
    bool test = true;
    int tentativas = 0;

    // Esses dois sempre fora do loop
    mt19937 rng(std::random_device{}());
    uniform_int_distribution<int> dist(0, v.size()-1);
    
    while (test){
        int valor = dist(rng);
        if(v[valor] == alvo){
            return tentativas;
        }
        if(tentativas == maxTentativas){
            test = false;
        }
        tentativas++;
    }
    // cout << "Tentativas realizadas: " << tentativas << endl;
    return 0;
}

// ---------------------------------------------------------
// Função: busca_hibrida
// Objetivo: combinar duas estratégias de busca:
//   (1) varre sequencialmente os K primeiros elementos (bom p/ localidade)
//   (2) se não achar, usa tentativas aleatórias até maxTentativas
//
// Quando é útil?
// - Se o alvo tem maior probabilidade de estar no início do vetor,
//   a parte sequencial encontra rápido.
// - Caso contrário, a fase aleatória pode "acertar" em elementos distantes
//   sem percorrer todo o vetor sequencialmente.
// ---------------------------------------------------------
int busca_hibrida(const std::vector<int>& v, int alvo, int K, unsigned long long maxTentativas) {
    // -------- Parte 1: busca sequencial nos primeiros K elementos --------
    // Varre de 0 até K-1 (limitando também pelo tamanho do vetor).
    // Vantagem: acesso contíguo → melhor localidade de memória.
    int tentativas = 0;
    for (int i = 0; i < K && i < (int)v.size(); i++) {
        if (v[i] == alvo) return tentativas;  // achou no prefixo
        tentativas++;
    }

    // -------- Parte 2: busca aleatória no vetor inteiro --------
    // Observação: esta versão sorteia em [0, N-1]. Em muitos casos,
    // restringir a [K, N-1] faz mais sentido (evita repetir o prefixo já checado).
    if (v.empty()) return -1;        // vetor vazio → não há o que buscar

    // Geradores para sorteio de índices válidos
    std::random_device rd;           // fonte de entropia (não determinística)
    std::mt19937 gen(rd());          // PRNG (Mersenne Twister)
    std::uniform_int_distribution<size_t> dist(0, v.size() - 1); // sorteia 0..N-1

    // Tenta até atingir o limite de tentativas aleatórias
    for (unsigned long long t = 0; t < maxTentativas; t++) {
        size_t idx = dist(gen);      // sorteia um índice
        if (v[idx] == alvo) {        // compara com o alvo
            return tentativas;         // achou durante a fase aleatória
        }
        tentativas++;
    }

    // Não encontrou nem na parte sequencial, nem na aleatória
    return -1;
}

int busca_com_filtro(const std::vector<int>& v, int alvo, unsigned long long maxTentativas) {
    if (v.empty()) return -1;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<size_t> dist(0, v.size() - 1);
    int tentativas = 0;

    // Heurística: só verifica índices pares
    for (unsigned long long t = 0; t < maxTentativas; t++) {
        size_t idx = dist(gen);
        if (idx % 2 != 0) continue;       // ignora índices ímpares
        if (v[idx] == alvo) return tentativas;
        tentativas++;
    }

    // Fallback: se não achou, faz busca linear completa
    for (size_t i = 0; i < v.size(); i++) {
        if (v[i] == alvo) return tentativas;
        tentativas++;
    }
    return -1; // não encontrado
}


int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Uso: " << argv[0] << " [linear|aleatoria]\n";
        return 1;
    }

    const int N = 1'000'000'000;
    const int K = 500'000;
    vector<int> v(N);
    for (int i = 0; i < N; i++) v[i] = i;
    int alvo = N - 10; // quase no final

    string modo = argv[1];
    int idx = -1;

    auto inicio = chrono::high_resolution_clock::now();

    if (modo == "linear") {
        cout << "=== Busca linear ===\n";
        idx = busca_linear(v, alvo);
    } 
    else if (modo == "aleatoria") {
        cout << "=== Busca aleatoria ===\n";
        idx = busca_aleatoria(v, alvo, 5'000'000'000);
    }
    else if (modo == "hibrida") {
        cout << "=== Busca hibrida ===\n";
        idx = busca_hibrida(v, alvo, K, 5'000'000'000);
    } 
    else if (modo == "filtro") {
        cout << "=== Busca com filtro ===\n";
        idx = busca_com_filtro(v, alvo, 5'000'000'000);
    }  
    else {
        cerr << "Modo invalido. Use 'linear' ou 'aleatoria'.\n";
        return 1;
    }

    auto fim = chrono::high_resolution_clock::now();
    chrono::duration<double> duracao = fim - inicio;
    cout << "Tempo de execucao: " << duracao.count() << " segundos" << endl;

    if (idx != -1)
        cout << "Tentativas: " << idx << endl;
    else
        cout << "Alvo NAO encontrado.\n";

    return 0;
}
