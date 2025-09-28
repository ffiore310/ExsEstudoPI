#include <iostream>
#include <omp.h>

// Nó básico de árvore binária
struct No {
    int valor;
    No* esq;
    No* dir;
    No(int v) : valor(v), esq(nullptr), dir(nullptr) {}
};

// -------------------------------------------------------------
// soma_arvore: soma os valores de todos os nós de uma árvore.
// Estratégia paralela: criar TAREFAS (OpenMP tasks) para cada
// subárvore esquerda e direita.
// -------------------------------------------------------------
int soma_arvore(No* raiz) {
    // Caso base da recursão: árvore vazia soma 0 (execução sequencial)
    if (!raiz) return 0;

    int soma_esq = 0, soma_dir = 0;

    // Cria uma TAREFA para computar a soma da subárvore ESQUERDA.
    // 'shared(soma_esq)' permite que a tarefa escreva no escopo atual.
    // Observação: cada tarefa escreve em uma variável distinta → sem corrida.
    #pragma omp task shared(soma_esq)
    soma_esq = soma_arvore(raiz->esq);

    // Cria outra TAREFA para a subárvore DIREITA.
    #pragma omp task shared(soma_dir)
    soma_dir = soma_arvore(raiz->dir);

    // Sincronização: espera as DUAS tarefas terminarem antes de somar.
    // Sem taskwait, poderíamos retornar antes das subtarefas concluírem.
    #pragma omp taskwait
    return raiz->valor + soma_esq + soma_dir;
}

int main() {
    // Monta uma arvorezinha de exemplo
    No* raiz = new No(1);
    raiz->esq = new No(2);
    raiz->dir = new No(3);
    raiz->esq->esq = new No(4);
    raiz->esq->dir = new No(5);

    double t0 = omp_get_wtime();
    int soma = 0;

    // Região paralela: cria o time de threads.
    #pragma omp parallel
    {
        // single: apenas UMA thread entra na chamada inicial.
        // A partir daqui, as tarefas criadas recursivamente poderão
        // ser executadas por QUALQUER thread do time.
        #pragma omp single
        soma = soma_arvore(raiz);
    }
    double t1 = omp_get_wtime();

    std::cout << "Soma dos nós = " << soma << " tempo = " << (t1 - t0) << "s\n";
}