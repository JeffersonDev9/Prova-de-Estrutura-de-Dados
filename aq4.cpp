#include <iostream>
using namespace std;

struct No {
    int valor; 
    No* prox; 
};

// Função recursiva para imprimir a lista
void imprimir(No* lista) {  // Imprime os elementos da lista
    if (lista == nullptr) {  
        cout << endl;    
        return;    
    }
    cout << lista->valor << " ";    // Imprime o valor do nó atual
    imprimir(lista->prox);       // Chama recursivamente para o próximo nó
}

// Função recursiva para buscar um valor na lista
bool buscar(No* lista, int x) {          // Busca um valor na lista
    if (lista == nullptr) return false;   // Se a lista estiver vazia, retorna falso
    if (lista->valor == x) return true;    // Se o valor for encontrado, retorna verdadeiro
    return buscar(lista->prox, x);    
}

// Função recursiva para remover um valor da lista
No* remover(No* lista, int x) {           
    if (lista == nullptr) return nullptr;      // Se a lista estiver vazia, retorna nulo

     // Se o valor for encontrado, remove o nó e retorna o próximo nó

    if (lista->valor == x) {
        No* temp = lista->prox;
        delete lista;
        return temp; // Retorna o novo início da lista
    }

    lista->prox = remover(lista->prox, x);   // Chama recursivamente para o próximo nó
    return lista; 
}

// Função para inserir no início
No* inserirInicio(No* lista, int x) {   
    No* novo = new No;      // Cria um novo nó
    novo->valor = x;       
    novo->prox = lista;   // Aponta o próximo do novo nó para o início atual da lista
    return novo;
}

// Liberar memória
void liberarLista(No* lista) {     
    if (lista == nullptr) return;  
    liberarLista(lista->prox);  // Chama recursivamente para o próximo nó
    delete lista;   
}

int main() {
    No* lista = nullptr;
    int opcao, valor;

    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Inserir elemento\n";
        cout << "2. Imprimir lista\n";
        cout << "3. Buscar elemento\n";
        cout << "4. Remover elemento\n";
        cout << "5. Sair\n";
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        switch (opcao) {
            case 1:
                cout << "Digite o valor: ";
                cin >> valor;
                lista = inserirInicio(lista, valor);  // Insere no início
                break;
            case 2:
                cout << "Lista: ";
                imprimir(lista);   // Imprime a lista
                break;
            case 3:
                cout << "Digite o valor a buscar: ";
                cin >> valor;
                cout << (buscar(lista, valor) ? "Encontrado" : "Nao encontrado") << endl;  // Busca o valor
                break;
            case 4:
                cout << "Digite o valor a remover: ";
                cin >> valor;
                lista = remover(lista, valor);  // Remove o valor
                break;
            case 5:
                cout << "Saindo...\n";  // Sai do programa
                break;
            default:
                cout << "Opcao invalida!\n";
        }
    } while (opcao != 5);

    liberarLista(lista); // Libera a memória alocada
    return 0;
}
