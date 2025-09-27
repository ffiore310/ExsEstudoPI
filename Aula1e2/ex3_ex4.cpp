#include <vector>
#include <random>
#include <iostream>
using namespace std;

// =========================================
// Função para calcular a média móvel (passagem por valor)
// =========================================
vector<double> media_movel_por_valor(vector<double> dados, size_t K) {
    // TODO: Usar soma inicial dos K primeiros elementos
    // TODO: Atualizar soma a cada passo removendo o primeiro e adicionando o próximo
    // TODO: Retornar vetor com médias

    vector<double> saida(dados.size()-K+1);

    for(int i = 0; i < dados.size() - K + 1; i++){
        double soma = 0;
        for(int j = i; j < K+i; j++){
            soma += dados[j];
        }
        saida[i] = soma / K;
    }

    return saida;
}

// =========================================
// Função para calcular a média móvel (passagem por referência)
// =========================================
vector<double> media_movel_por_referencia(const vector<double>& dados, size_t K) {
    // TODO: Mesma lógica da versão por valor
    // TODO: Não copiar o vetor original
    vector<double> saida(dados.size()-K+1);

    for(int i = 0; i < dados.size() - K + 1; i++){
        double soma = 0;
        for(int j = i; j < K+i; j++){
            soma += dados[j];
        }
        saida[i] = soma / K;
    }

    return saida;
}

// =========================================
// Função para calcular a média móvel (passagem por ponteiro)
// =========================================
vector<double> media_movel_por_ponteiro(const double* ptr, size_t N, size_t K) {
    // TODO: Implementar usando aritmética de ponteiros
    // Exemplo: *(ptr + i) acessa o elemento i
    cout << *ptr << endl;
     vector<double> saida(N-K+1);

    for(int i = 0; i < N - K + 1; i++){
        double soma = 0;
        for(int j = i; j < K+i; j++){
            soma += *(ptr+j);
        }
        saida[i] = soma / K;
    }

    return saida;
}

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
    const int N = 100;
    const int K = 20;
    vector<double> leituras;
    vector<double> medias_ref;
    vector<double> medias_valor;
    vector<double> medias_ptr;

    leituras = gerar_leituras(N);

    medias_ref = media_movel_por_referencia(leituras, K);
    medias_valor = media_movel_por_valor(leituras, K);
    medias_ptr = media_movel_por_ponteiro(&leituras[0], N, K);

    for (size_t i = 0; i < medias_valor.size(); i++) {
        if (medias_ptr[i] != medias_valor[i]){
            cout << "INVALIDO!!!!!" << endl;
            return 0;
        };
    }

    cout << "JOIA!" << endl;

    return 0;
}