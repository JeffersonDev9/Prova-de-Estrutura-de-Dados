#include <iostream>
using namespace std;

// Estrutura do nó da lista
struct No {
    int dado; 
    No* anterior;
    No* proximo;
};

// Criar um novo nó
No* criarNo(int valor) {  // Aloca memória e inicializa o nó
    No* novo = new No();
    novo->dado = valor; // Define o valor do nó
    novo->anterior = novo->proximo = nullptr;  // Inicializa os ponteiros
    return novo;
}

// Inserir no início
void inserirInicio(No*& cabeca, int valor) {  
    No* novo = criarNo(valor); 

    if (cabeca == nullptr) { // lista vazia
        cabeca = novo;  // novo nó é a cabeça
        cabeca->proximo = cabeca; 
        cabeca->anterior = cabeca; 
    } else {  // lista não vazia
        No* ultimo = cabeca->anterior;  

        novo->proximo = cabeca; // novo aponta para a cabeça
        novo->anterior = ultimo;  // novo aponta para o último

        ultimo->proximo = novo; 
        cabeca->anterior = novo;  

        cabeca = novo; // o novo passa a ser a cabeça
    }
}

// Inserir no fim
void inserirFim(No*& cabeca, int valor) {  
    No* novo = criarNo(valor);  

    if (cabeca == nullptr) { 
        cabeca = novo;   // novo nó é a cabeça
        cabeca->proximo = cabeca;
        cabeca->anterior = cabeca;
    } else {
        No* ultimo = cabeca->anterior;  

        ultimo->proximo = novo;
        novo->anterior = ultimo;
        novo->proximo = cabeca;
        cabeca->anterior = novo;
    }
}

// Remover nó com valor específico
void remover(No*& cabeca, int valor) {  // Verifica se a lista está vazia
    if (cabeca == nullptr) {
        cout << "Lista vazia!\n"; 
        return;
    }

    No* atual = cabeca;   // Percorre a lista para encontrar o valor
    No* apagar = nullptr;    // Nó a ser removido

    do {    // Percorre a lista circular
        if (atual->dado == valor) {   // Encontrou o valor
            apagar = atual; 
            break;
        }
        atual = atual->proximo;  // Move para o próximo nó
    } while (atual != cabeca);   // Continua até voltar à cabeça

    if (apagar == nullptr) {   // Valor não encontrado
        cout << "Elemento nao encontrado!\n";
        return;
    }
    // Ajusta os ponteiros para remover o nó
    if (apagar->proximo == apagar && apagar->anterior == apagar) {   
        cabeca = nullptr; // só tinha 1 elemento
    } else {
        No* anterior = apagar->anterior;  
        No* proximo = apagar->proximo;    // nó antes e depois do que será removido

        anterior->proximo = proximo;
        proximo->anterior = anterior;

        if (apagar == cabeca)
            cabeca = proximo; // atualiza a cabeça se remover o primeiro
    }

    delete apagar;
}

// Mostrar lista
void mostrar(No* cabeca) {    // Verifica se a lista está vazia
    if (cabeca == nullptr) {
        cout << "Lista vazia!\n";
        return;
    }

    No* temp = cabeca;   // Percorre e imprime os elementos
    do {
        cout << temp->dado << " ";   // Imprime o dado do nó atual
        temp = temp->proximo;
    } while (temp != cabeca);   // Continua até voltar à cabeça
    cout << endl;
}

// Programa principal com menu
int main() {
    No* cabeca = nullptr;
    int opcao, valor;

    do {
        cout << "\n--- MENU LISTA CIRCULAR DUPLAMENTE ENCADEADA ---\n";
        cout << "1. Inserir no inicio\n";
        cout << "2. Inserir no fim\n";
        cout << "3. Remover elemento\n";
        cout << "4. Mostrar lista\n";
        cout << "0. Sair\n";
        cout << "Escolha: ";
        cin >> opcao;

        switch (opcao) {
            case 1:
                cout << "Digite o valor a inserir no inicio: ";
                cin >> valor;
                inserirInicio(cabeca, valor);
                break;
            case 2:
                cout << "Digite o valor a inserir no fim: ";
                cin >> valor;
                inserirFim(cabeca, valor);
                break;
            case 3:
                cout << "Digite o valor a remover: ";
                cin >> valor;
                remover(cabeca, valor);
                break;
            case 4:
                cout << "Lista: ";
                mostrar(cabeca);
                break;
            case 0:
                cout << "Encerrando programa...\n";
                break;
            default:
                cout << "Opcao invalida!\n";
        }
    } while (opcao != 0);

    return 0;
}