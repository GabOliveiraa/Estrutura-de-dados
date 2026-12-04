#include <iostream>

using namespace std;

// Exercicio 6.3 - Verifica se a ordem respeita as dependencias.
bool ordemValida(int ordem[]) {
    int posicao[4];

    // Guarda a posicao de cada tarefa
    for (int i = 0; i < 4; i++) {
        posicao[ordem[i]] = i;
    }

    int acordar = posicao[0];
    int banho = posicao[1];
    int dentes = posicao[2];
    int cafe = posicao[3];

    // Verifica as dependencias das tarefas
    if (acordar < banho && acordar < dentes && dentes < cafe) {
        return true;
    } else {
        return false;
    }
}

int main() {
    // 0 = Acordar
    // 1 = Tomar banho
    // 2 = Escovar os dentes
    // 3 = Tomar cafe

    int listas[3][4] = {
        {0, 1, 3, 2}, // A
        {0, 2, 3, 1}, // B
        {1, 0, 2, 3}  // C
    };

    char letras[] = {'A', 'B', 'C'};

    for (int i = 0; i < 3; i++) {
        cout << ">> " << letras[i] << ": ";

        if (ordemValida(listas[i])) {
            cout << "Valida" << endl;
        } else {
            cout << "Invalida" << endl;
        }
    }

    return 0;
}