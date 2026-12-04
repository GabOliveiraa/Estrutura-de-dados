#include <iostream>
#include <vector>
#include <queue>
#include <string>

using namespace std;

// Exercicio 6.2 - BFS no grafo de palavras.
void bfs(vector<vector<int>>& grafo, vector<string>& nomes, int destino) {

    vector<int> distancia(nomes.size(), -1);
    vector<string> caminho(nomes.size());
    queue<int> fila;

    fila.push(0);
    distancia[0] = 0;
    caminho[0] = nomes[0];

    while (!fila.empty()) {
        int atual = fila.front();
        fila.pop();

        // Verifica se chegou ao destino
        if (atual == destino) {
            cout << caminho[atual] << endl;
            cout << ">> Distancia: " << distancia[atual] << endl;
            return;
        }

        // Percorre os vizinhos
        for (int vizinho : grafo[atual]) {

            // Verifica se ja foi visitado
            if (distancia[vizinho] == -1) {
                distancia[vizinho] = distancia[atual] + 1;

                caminho[vizinho] = caminho[atual] + " -> " + nomes[vizinho];

                fila.push(vizinho);
            }
        }
    }

    cout << "Caminho nao encontrado" << endl;
}

int main() {
    vector<string> nomes = { "JATO", "TATO", "GATO", "GRATO", "CHATO", "GADO" };

    vector<vector<int>> grafo = {
        {1, 2},  // JATO -> TATO e GATO
        {2, 4},  // TATO -> GATO e CHATO
        {3, 5},  // GATO -> GRATO e GADO
        {5},     // GRATO -> GADO
        {5},     // CHATO -> GADO
        {}       // GADO
    };

    cout << ">> Caminho ate GATO: ";
    bfs(grafo, nomes, 2);

    cout << endl;

    // cout << ">> Caminho ate GADO: ";
    // bfs(grafo, nomes, 5);

    return 0;
}