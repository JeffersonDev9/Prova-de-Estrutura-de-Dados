#include <iostream>
using namespace std;

// Função recursiva para exibir os pares e somar
int somap(int n) {
    if (n <= 0) {
        cout << 0; // caso base, começa pelo zero
        return 0;
    }
    if (n % 2 != 0) {
        n--; // se for ímpar, reduz para o par anterior
    }

    int soma = somap(n - 2) + n; // chamada recursiva
    cout << " + " << n; // exibe o par atual
    return soma;
}

int main() {
    int n;
    cout << "digite um numero: ";
    cin >> n;

    int resultado = somap(n); 
    cout << " = " << resultado << endl;  // exibe o resultado final

    return 0;
}
