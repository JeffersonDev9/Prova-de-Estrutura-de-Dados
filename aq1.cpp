#include <iostream>
using namespace std;

class Recursividade {
public:
    // Funcao 1: calculo do fatorial de um numero
    // Complexidade: O(n)
    int f1(int n) {
        if (n == 0)          // Caso base: fatorial de 0 e 1
            return 1;
        else
            return n * f1(n - 1);  // Chamada recursiva: n! = n * (n-1)!
    }

    // Funcao 2: sequencia definida por f(n) = f(n-1) + 2*f(n-2)
    // Complexidade: O(2^n) - exponencial devido às chamadas duplas
    int f2(int n) {
        if (n == 0 || n == 1)  // Casos base: f(0) = 1, f(1) = 1
            return 1;
        else
            return f2(n - 1) + 2 * f2(n - 2);  // Chamada recursiva dupla
    }

    // Funcao 3: impressao em ordem decrescente e depois crescente
    // Demonstra o conceito de "ida e volta" na recursao
    void f3(int n) {
        if (n == 0) {
            cout << "Zero ";  // Ponto de parada da recursao
        } else {
            cout << n << " ";  // Impressao na "ida" (decrescente)
            f3(n - 1);        // Chamada recursiva
            cout << n << " ";  // Impressao na "volta" (crescente)
        }
    }
};

int main() {
    Recursividade r;
    int opcao, valor;
    
    do {
        // Menu interativo
        cout << "\n=== MENU DE RECURSIVIDADE ===" << endl;
        cout << "1. Calcular fatorial (f1)" << endl;
        cout << "2. Calcular sequencia f(n) = f(n-1) + 2*f(n-2) (f2)" << endl;
        cout << "3. Imprimir sequencia especial (f3)" << endl;
        cout << "4. Executar todos os exemplos predefinidos" << endl;
        cout << "0. Sair" << endl;
        cout << "Escolha uma opcao: ";
        cin >> opcao;
        
        switch(opcao) {
            case 1:
                cout << "Digite um numero para calcular o fatorial: ";
                cin >> valor;
                if (valor >= 0)
                    cout << "f1(" << valor << ") = " << r.f1(valor) << endl;
                else
                    cout << "Erro: numero deve ser nao-negativo!" << endl;
                break;
                
            case 2:
                cout << "Digite um numero para a sequencia: ";
                cin >> valor;
                if (valor >= 0)
                    cout << "f2(" << valor << ") = " << r.f2(valor) << endl;
                else
                    cout << "Erro: numero deve ser nao-negativo!" << endl;
                break;
                
            case 3:
                cout << "Digite um numero para a sequencia especial: ";
                cin >> valor;
                if (valor >= 0) {
                    cout << "f3(" << valor << ") = ";
                    r.f3(valor);
                    cout << endl;
                } else {
                    cout << "Erro: numero deve ser nao-negativo!" << endl;
                }
                break;
                
            case 4:
                // Executa os exemplos predefinidos do codigo original
                cout << "\n--- Exemplos Predefinidos ---" << endl;
                
                cout << "f1(0) = " << r.f1(0) << endl;
                cout << "f1(1) = " << r.f1(1) << endl;
                cout << "f1(5) = " << r.f1(5) << endl;

                cout << "f2(0) = " << r.f2(0) << endl;
                cout << "f2(1) = " << r.f2(1) << endl;
                cout << "f2(5) = " << r.f2(5) << endl;

                cout << "f3(3) = ";
                r.f3(3);
                cout << endl;
                break;
                
            case 0:
                cout << "Saindo do programa..." << endl;
                break;
                
            default:
                cout << "Opcao invalida! Tente novamente." << endl;
        }
        
    } while (opcao != 0);
    
    return 0;
}