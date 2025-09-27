#include <vector>
#include <random>
#include <iostream>
using namespace std;

void produtoIngenuo(vector<double>& A, vector<double>& B, vector<double>& C, int N) {
    // TODO: loop i
    // TODO: loop k
    // TODO: C[i] += A[i] * B[k];

    for(int i = 0; i < N; i++){
        C[i] = 0.0;
        double produto = 0.0;
        for(int k = 0; k < N; k++){
            produto += A[i]*B[k];
        }
        C[i] = produto;
    }
}

// void produtoIngenuo(vector<double>& A, vector<double>& B, vector<double>& C, int N) {
//     // Percorre cada posição do vetor C
//     for (int i = 0; i < N; i++) {
//         C[i] = 0.0; // inicializa C[i] em zero

//         // Para cada A[i], percorre todo o vetor B
//         for (int k = 0; k < N; k++) {
//             C[i] += A[i] * B[k]; // acumula o produto
//         }
//     }
// }

void produtoTiling(vector<double>& A, vector<double>& B, vector<double>& C, int N, int Bsize) {
    // TODO: loop externo sobre blocos de B
    // TODO: loop i sobre elementos de A
    // TODO: loop k dentro do bloco de B
    for(int b = 0; b < N; b+=Bsize){

        int final_do_bloco = min(b+Bsize, N);

        for(int i = 0; i < N; i++){
            double produto = 0.0;
            for(int j = 0; j < final_do_bloco; j++){
                produto += A[i]*B[j];
            }
            C[i] = produto;
        }
    }
}

int main() {
    // exemplo de teste
    const int N = 3;
    const int size = 2;

    vector<double> A = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
    vector<double> B = {4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
    vector<double> C (N);
    vector<double> D (N);

    produtoIngenuo(A, B, C, N);

    cout << "Vetor Ingenuo:" << endl;
    for (size_t i = 0; i < C.size(); i++) {
        cout << "C[" << i << "] = " << C[i] << endl;
    }

    produtoTiling(A,B,D,N, size);

    cout << "Vetor Tiling:" << endl;
    for (size_t i = 0; i < D.size(); i++) {
        cout << "D[" << i << "] = " << D[i] << endl;
    }

    return 0;
}