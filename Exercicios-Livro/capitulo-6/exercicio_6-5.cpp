#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// Exercicio 6.5 - Verifica se um grafo direcionado e uma arvore com raiz.
bool ehArvore(const vector<vector<int>>& grafo) {
    int n = grafo.size();

    if (n == 0) {
        return false;
    }

    vector<bool> visitado(n, false);
    queue<int> fila;

    // Comeca pela raiz
    fila.push(0);
    visitado[0] = true;

    int total = 0;

    while (!fila.empty()) {
        int atual = fila.front();
        fila.pop();

        total++;

        for (int vizinho : grafo[atual]) {

            // Uma arvore nao pode chegar novamente
            // a um vertice ja visitado
            if (visitado[vizinho]) {
                return false;
            }

            visitado[vizinho] = true;
            fila.push(vizinho);
        }
    }

    // Verifica se todos os vertices foram visitados
    return total == n;
}

// Mostra o resultado de cada grafo
void mostrar(char letra, const vector<vector<int>>& grafo) {
    cout << letra << ": ";

    if (ehArvore(grafo)) {
        cout << "Arvore" << endl;
    } else {
        cout << "Nao e arvore" << endl;
    }
}

int main() {
    vector<vector<int>> A = {
        {1, 2},
        {3, 4},
        {},
        {},
        {}
    };

    vector<vector<int>> B = {
        {1, 2},
        {},
        {3, 4},
        {1},
        {0}
    };

    vector<vector<int>> C = {
        {1, 2},
        {},
        {3},
        {}
    };
    cout << ">> ";
    mostrar('A', A);
    cout << ">> ";
    mostrar('B', B);
    cout << ">> ";
    mostrar('C', C);

    return 0;
}