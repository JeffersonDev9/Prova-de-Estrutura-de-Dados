// tem que comecar da posicao zero

#include <iostream>
using namespace std;

// Estrutura de nó da lista duplamente encadeada
struct Node {
    int dado;
    Node* ant;
    Node* prox;
};

// Função para criar novo nó
Node* criarNo(int valor) {
    Node* novo = new Node;   // Aloca memória para o novo nó
    novo->dado = valor;
    novo->ant = nullptr;    // Inicializa os ponteiros
    novo->prox = nullptr; 
    return novo;
}

// Inserir elemento em qualquer posição da lista
void inserir(Node*& cabeca, int valor, int pos) { 
    Node* novo = criarNo(valor);    // Cria o novo nó

    if (pos == 0) { // Inserir no início
        novo->prox = cabeca;      // Aponta o novo nó para a cabeça atual 
        if (cabeca) cabeca->ant = novo;   // Atualiza o ponteiro anterior da cabeça
        cabeca = novo;
        return;
    }

    Node* atual = cabeca;     // Percorre a lista até a posição desejada
    int cont = 0;          // Contador de posições
    while (atual && cont < pos - 1) {  
        atual = atual->prox;
        cont++;
    }

    if (!atual) {    // Se a posição for inválida
        cout << "Posição inválida!" << endl;
        delete novo;
        return;
    }
     // Inserção no meio ou no fim
    novo->prox = atual->prox;
    if (atual->prox) atual->prox->ant = novo;
    atual->prox = novo;
    novo->ant = atual;
}

// Impressão recursiva
void imprimirRecursivo(Node* cabeca) {    
    if (cabeca == nullptr) {   
        cout << "NULL" << endl;    
        return;
    }
    cout << cabeca->dado << " <-> ";     // Imprime o dado do nó atual
    // Chamada recursiva para o próximo nó
    imprimirRecursivo(cabeca->prox);
}

// Buscar elemento
Node* buscar(Node* cabeca, int valor) {    // Percorre a lista para encontrar o valor
    Node* atual = cabeca;
    while (atual) {      // Enquanto não chegar ao fim da lista
        if (atual->dado == valor) return atual;    // Retorna o nó se encontrado
        atual = atual->prox;   // Move para o próximo nó
    }
    return nullptr;
}

// Excluir elemento em qualquer posição
void excluir(Node*& cabeca, int pos) {     // Verifica se a lista está vazia
    if (!cabeca) {      
        cout << "Lista vazia!" << endl;
        return;
    }

    Node* atual = cabeca;      // Percorre a lista até a posição desejada
    int cont = 0;

    if (pos == 0) { // remover primeiro
        cabeca = cabeca->prox;    // Atualiza a cabeça para o próximo nó
        if (cabeca) cabeca->ant = nullptr;     
        delete atual;    
        return;
    }

    while (atual && cont < pos) {     // Percorre até a posição desejada
        atual = atual->prox;
        cont++; 
    }

    if (!atual) {
        cout << "Posição inválida!" << endl;
        return;
    }

    if (atual->ant) atual->ant->prox = atual->prox;    // Atualiza o ponteiro do nó anterior
    if (atual->prox) atual->prox->ant = atual->ant;    // Atualiza o ponteiro do próximo nó
     // Libera a memória do nó removido
    delete atual;
}

// ---------------- MENU INTERATIVO ----------------
int main() {
    Node* lista = nullptr;
    int opcao, valor, pos;

    do {
        cout << "\n===== MENU LISTA DUPLAMENTE ENCADEADA =====" << endl;
        cout << "1 - Inserir elemento" << endl;
        cout << "2 - Imprimir lista" << endl;
        cout << "3 - Buscar elemento" << endl;
        cout << "4 - Excluir elemento" << endl;
        cout << "5 - Sair" << endl;
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        switch (opcao) {
            case 1:
                cout << "Digite o valor: ";
                cin >> valor;
                cout << "Digite a posicao: ";
                cin >> pos;
                inserir(lista, valor, pos);
                break;

            case 2:
                cout << "Lista: ";
                imprimirRecursivo(lista);
                break;

            case 3:
                cout << "Digite o valor para buscar: ";
                cin >> valor;
                if (buscar(lista, valor))
                    cout << "Elemento encontrado!" << endl;
                else
                    cout << "Elemento nao encontrado!" << endl;
                break;

            case 4:
                cout << "Digite a posicao para excluir: ";
                cin >> pos;
                excluir(lista, pos);
                break;

            case 5:
                cout << "Saindo..." << endl;
                break;

            default:
                cout << "Opcao invalida!" << endl;
        }
    } while (opcao != 5);

    return 0;
}

