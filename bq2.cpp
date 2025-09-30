#include <iostream>
using namespace std;

typedef struct Reg {  // nó da pilha
    int info;        
    Reg* prox;
} No;

typedef struct TipoPilha { // estrutura da pilha
    No* Topo;
    int tamanho;
} Pilha;

// Inicializar pilha
void inicializar(Pilha &p) {
    p.Topo = nullptr;   // pilha vazia
    p.tamanho = 0;
}

// a) Inserir elemento (push)
void push(Pilha &p, int valor) {
    No* novo = new No; 
    novo->info = valor;
    novo->prox = p.Topo;
    p.Topo = novo;
    p.tamanho++;    
}

// b) Excluir elemento (pop)
bool pop(Pilha &p, int &removido) {
    if (p.Topo == nullptr) {
        return false; // pilha vazia
    }
    No* temp = p.Topo;
    removido = temp->info;
    p.Topo = temp->prox;
    delete temp;
    p.tamanho--;
    return true;
}

// c) Listar o conteúdo da pilha
void listar(Pilha p) {
    No* atual = p.Topo;
    cout << "Pilha: ";
    while (atual != nullptr) {
        cout << atual->info << " ";
        atual = atual->prox;
    }
    cout << endl;
}

// d) Verificar se um dado elemento está presente
bool buscar(Pilha p, int valor) {
    No* atual = p.Topo;
    while (atual != nullptr) {
        if (atual->info == valor) {
            return true;
        }
        atual = atual->prox;
    }
    return false;
}

// Programa com menu interativo
int main() {
    Pilha p;
    inicializar(p);

    int opcao, valor, removido;

    do {
        cout << "\n===== MENU PILHA =====\n";
        cout << "1 - Inserir elemento\n";
        cout << "2 - Remover elemento\n";
        cout << "3 - Listar elementos\n";
        cout << "4 - Buscar elemento\n";
        cout << "0 - Sair\n";
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        switch(opcao) {
            case 1:
                cout << "Digite o valor a inserir: ";
                cin >> valor;
                push(p, valor);
                cout << "Elemento inserido!\n";
                break;
            case 2:
                if (pop(p, removido)) {
                    cout << "Elemento removido: " << removido << endl;
                } else {
                    cout << "Pilha vazia, nada a remover.\n";
                }
                break;
            case 3:
                listar(p);
                break;
            case 4:
                cout << "Digite o valor a buscar: ";
                cin >> valor;
                if (buscar(p, valor)) {
                    cout << "Elemento encontrado na pilha!\n";
                } else {
                    cout << "Elemento nao encontrado.\n";
                }
                break;
            case 0:
                cout << "Encerrando programa...\n";
                break;
            default:
                cout << "Opcao invalida!\n";
        }

    } while(opcao != 0);

    return 0;
}
