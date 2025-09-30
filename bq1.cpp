#include <iostream>
using namespace std;

// Estrutura do nó da lista
struct No {
    int info;     // campo de informação
    No* prox;     // ponteiro para o próximo nó
};

// Função para criar lista vazia
No* criarLista() {
    return nullptr; // lista vazia é um ponteiro nulo
}

// Função para inserir elemento no final da lista
No* inserirElemento(No* lista, int valor) {
    No* novo = new No;
    novo->info = valor;
    novo->prox = nullptr;

    if (lista == nullptr) {
        // Primeiro elemento
        return novo;
    } else {
        No* aux = lista;
        while (aux->prox != nullptr) {
            aux = aux->prox;
        }
        aux->prox = novo;
        return lista;
    }
}

// Função para percorrer a lista e imprimir
void percorrerLista(No* lista) {
    if (lista == nullptr) {
        cout << "A lista está vazia.\n";
        return;
    }
    cout << "Elementos da lista: ";
    No* aux = lista;
    while (aux != nullptr) {
        cout << aux->info << " ";
        aux = aux->prox;
    }
    cout << endl;
}

// Função para contar elementos
int contarElementos(No* lista) {
    int cont = 0;
    No* aux = lista;
    while (aux != nullptr) {
        cont++;
        aux = aux->prox;
    }
    return cont;
}

// Programa principal com menu
int main() {
    No* lista = criarLista();
    int opcao, valor;

    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Inserir elemento\n";
        cout << "2. Percorrer lista\n";
        cout << "3. Contar elementos\n";
        cout << "0. Sair\n";
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        switch (opcao) {
            case 1:
                cout << "Digite o valor: ";
                cin >> valor;
                lista = inserirElemento(lista, valor);
                cout << "Elemento inserido com sucesso!\n";
                break;

            case 2:
                percorrerLista(lista);
                break;

            case 3:
                cout << "Numero de elementos: " << contarElementos(lista) << endl;
                break;

            case 0:
                cout << "Encerrando o programa...\n";
                break;

            default:
                cout << "Opcao invalida. Tente novamente.\n";
        }
    } while (opcao != 0);

    return 0;
}
