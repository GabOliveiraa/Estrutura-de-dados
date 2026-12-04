#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>

using namespace std;

// Exercicio 6.1 - BFS: menor caminho em numero de arestas.
int main() {
    vector<string> nomes = {"A", "B", "C", "D", "E", "F"};
    vector<vector<int>> grafo = {
        {1, 2}, // A -> B e C
        {5, 3}, // B (cima) -> F e D
        {3, 4}, // C (baixo)-> D e E
        {},     // D (sem conexão)
        {5},    // E -> F
        {}      // F (sem conexão)
    };

    queue<int> fila;
    vector<int> distancia(6, -1), anterior(6, -1);
    fila.push(0);
    distancia[0] = 0;

    // Visita os vertices por nivel e guarda o caminho.
    while (!fila.empty()) {
        int atual = fila.front();
        fila.pop();
        if (atual == 5) break;

        for (int vizinho : grafo[atual]) {
            if (distancia[vizinho] == -1) {
                distancia[vizinho] = distancia[atual] + 1;
                anterior[vizinho] = atual;
                fila.push(vizinho);
            }
        }
    }

    vector<int> caminho;
    for (int i = 5; i != -1; i = anterior[i]) {
        caminho.push_back(i);
    }
    reverse(caminho.begin(), caminho.end());

    cout << "\n>> Caminho: ";
    for (int i = 0; i < (int)caminho.size(); i++) {
        if (i > 0) cout << " -> ";
        cout << nomes[caminho[i]];
    }
    cout << "\n>> Distancia: " << distancia[5] << " arestas\n";
    return 0;
}
