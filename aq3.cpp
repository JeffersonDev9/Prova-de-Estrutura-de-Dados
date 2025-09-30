#include <iostream>
using namespace std;

// Função recursiva para calcular a * b
int p(int a, int b) { // Calcula a * b usando soma repetida
    if (b == 1) { 
        return a; // caso base
    } else {
        return p(a, b - 1) + a; // passo recursivo
    }
}

int main() {
    int a, b; 
    cout << "digite dois numeros: ";
    cin >> a >> b; // lê os dois números

    if (b < 1) {  // validação do segundo número
        cout << "o valor de b deve ser maior ou igual a 1." << endl; 
    } else {
        cout << a << " * " << b << " = " << p(a, b) << endl; // exibe o resultado
    }

    return 0;
}
