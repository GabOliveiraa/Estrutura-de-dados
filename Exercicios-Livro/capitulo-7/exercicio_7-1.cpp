#include <iostream>
#include <vector>
using namespace std;

// Exercicio 7.1 - Caminho minimo em grafos
// O gabarito do livro possui um erro.
// O ciclo tem peso 2 + 2 - 1 = 3.
// Conforme a errata oficial, existe um caminho minimo.
// Resultado: 4.
// Fonte: https://www.adit.io/errata-edition-1.html

const int INF = 9999;

struct Aresta {
    int origem;
    int destino;
    int peso;
};

// Dijkstra - Utilizado nos grafos A e B
void dijkstra(int n, vector<Aresta>& arestas) {
    vector<int> custo(n, INF);
    vector<bool> visitado(n, false);

    custo[0] = 0;

    for (int passo = 0; passo < n; passo++) {
        int atual = -1;

        // Procura o vertice de menor custo
        for (int i = 0; i < n; i++) {
            if (!visitado[i]) {
                if (atual == -1 || custo[i] < custo[atual]) {
                    atual = i;
                }
            }
        }

        if (atual == -1 || custo[atual] == INF) {
            break;
        }

        visitado[atual] = true;

        // Atualiza o custo dos vizinhos
        for (Aresta a : arestas) {
            if (a.origem == atual) {
                int novoCusto = custo[atual] + a.peso;

                if (novoCusto < custo[a.destino]) {
                    custo[a.destino] = novoCusto;
                }
            }
        }
    }

    cout << "| Peso: " << custo[n - 1] << endl;
}

// Bellman-Ford - Utilizado no grafo C
// Permite trabalhar com pesos negativos

// O gabarito afirma que existe um ciclo negativo,
// mas a soma dos pesos do ciclo é 3.
// Portanto, o menor caminho possui peso 4.
void bellmanFord(int n, vector<Aresta>& arestas) {
    vector<int> custo(n, INF);

    custo[0] = 0;

    // Atualiza os custos das arestas
    for (int i = 0; i < n - 1; i++) {
        for (Aresta a : arestas) {
            if (custo[a.origem] != INF) {
                int novoCusto = custo[a.origem] + a.peso;

                if (novoCusto < custo[a.destino]) {
                    custo[a.destino] = novoCusto;
                }
            }
        }
    }

    // Verifica se existe um ciclo negativo
    for (Aresta a : arestas) {
        if (custo[a.origem] != INF &&
            custo[a.origem] + a.peso < custo[a.destino]) {

            cout << ">> Existe um ciclo negativo" << endl;
            return;
        }
    }

    cout << "| Peso: " << custo[n - 1] << endl;
}

int main() {
    // Cada aresta possui origem, destino e peso

    // Grafo A
    vector<Aresta> A = {
        {0, 1, 5},
        {0, 2, 2},
        {2, 1, 8},
        {1, 3, 4},
        {1, 4, 2},
        {2, 4, 7},
        {3, 4, 6},
        {3, 5, 3},
        {4, 5, 1}
    };

    // Grafo B
    vector<Aresta> B = {
        {0, 1, 10},
        {1, 2, 20},
        {2, 3, 1},
        {3, 1, 1},
        {2, 4, 30}
    };

    // Grafo C
    vector<Aresta> C = {
        {0, 1, 2},
        {0, 2, 2},
        {2, 1, 2},
        {1, 3, 2},
        {3, 2, -1},
        {1, 4, 2},
        {3, 4, 2}
    };

    cout << ">> Grafo A: ";
    dijkstra(6, A);

    cout << ">> Grafo B: ";
    dijkstra(5, B);

    cout << ">> Grafo C: ";
    bellmanFord(5, C);

    // Teste extra com ciclo negativo
    C[3].peso = -2;

    cout << ">> Grafo C negativo: ";
    bellmanFord(5, C);
    
    return 0;
}
