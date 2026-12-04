#include <iostream>
#include <vector>
#include <queue>
#include <string>

using namespace std;

// Exercicio 6.4 - Ordenacao topologica usando uma fila.
int main() {
    string tarefas[] = {
        "Acordar",
        "Praticar exercicio",
        "Tomar banho",
        "Escovar os dentes",
        "Trocar de roupa",
        "Embrulhar o lanche",
        "Tomar cafe da manha"
    };

    // Ordem de dependencia das tarefas
    vector<vector<int>> grafo = {
        {1, 3, 5}, // Acordar
        {2},       // Praticar exercicio
        {4},       // Tomar banho
        {6},       // Escovar os dentes
        {},        // Trocar de roupa
        {},        // Embrulhar o lanche
        {}         // Tomar cafe da manha
    };

    int dependencias[7] = {0};
    queue<int> fila;

    // Conta as dependencias de cada tarefa
    for (int i = 0; i < 7; i++) {
        for (int vizinho : grafo[i]) {
            dependencias[vizinho]++;
        }
    }

    // Adiciona as tarefas sem dependencias na fila
    for (int i = 0; i < 7; i++) {
        if (dependencias[i] == 0) {
            fila.push(i);
        }
    }

    int contador = 0;

    // Executa as tarefas na ordem permitida
    while (!fila.empty()) {
        int atual = fila.front();
        fila.pop();

        contador++;
        cout << contador << " - ";
        cout << tarefas[atual] << endl;

        // Libera as proximas tarefas
        for (int vizinho : grafo[atual]) {
            dependencias[vizinho]--;

            if (dependencias[vizinho] == 0) {
                fila.push(vizinho);
            }
        }
    }

    if (contador != 7) {
        cout << "Existe um ciclo de dependencias" << endl;
    }

    return 0;
}