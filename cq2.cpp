#include <iostream>

using namespace std;

class ListaDupla {
private:
    // Estrutura do no da lista duplamente encadeada
    struct NO {
        int info;       // Informacao armazenada no no
        NO *ant;        // Ponteiro para o no anterior
        NO *prox;       // Ponteiro para o proximo no
    };
    
    NO *inicio;         // Ponteiro para o primeiro elemento da lista
    NO *fim;            // Ponteiro para o ultimo elemento da lista
    int tamanho;        // Quantidade de elementos na lista

public:
    // Construtor: inicializa lista vazia
    ListaDupla() {
        inicio = NULL;
        fim = NULL;
        tamanho = 0;
    }

    // Verifica se a lista esta vazia
    bool ListaVaziaLD() { 
        return tamanho == 0; 
    }

    // Busca um elemento na lista (auxiliar para evitar duplicadas)
    bool Buscar(int k) {
        NO *atual = inicio;
        while (atual != NULL) {
            if (atual->info == k) return true;
            atual = atual->prox;
        }
        return false;
    }

    // Insere elemento no inicio da lista (se nao existir)
    void InserirInicioLD(int k) {
        if (Buscar(k)) {
            cout << "Elemento " << k << " ja existe na lista. Insercao cancelada.\n";
            return;
        }
        
        NO *novo = new NO;
        novo->info = k;
        novo->ant = NULL;
        
        if (ListaVaziaLD()) {
            // Lista vazia: novo no e o unico elemento
            novo->prox = NULL;
            inicio = fim = novo;
        } else {
            // Lista nao vazia: ajusta ponteiros
            novo->prox = inicio;
            inicio->ant = novo;
            inicio = novo;
        }
        tamanho++;
        cout << "Elemento " << k << " inserido no inicio.\n";
    }

    // Insere elemento no final da lista (se nao existir)
    void InserirFimLD(int k) {
        if (Buscar(k)) {
            cout << "Elemento " << k << " ja existe na lista. Insercao cancelada.\n";
            return;
        }
        
        NO *novo = new NO;
        novo->info = k;
        novo->prox = NULL;
        
        if (ListaVaziaLD()) {
            // Lista vazia: novo no e o unico elemento
            novo->ant = NULL;
            inicio = fim = novo;
        } else {
            // Lista nao vazia: ajusta ponteiros
            novo->ant = fim;
            fim->prox = novo;
            fim = novo;
        }
        tamanho++;
        cout << "Elemento " << k << " inserido no fim.\n";
    }

    // Remove elemento do inicio da lista
    void RemoverInicioLD() {
        if (ListaVaziaLD()) {
            cout << "Lista vazia! Nada a remover.\n";
            return;
        }
        
        NO *temp = inicio;
        int elementoRemovido = inicio->info;
        
        if (inicio == fim) {
            // Lista com apenas um elemento
            inicio = fim = NULL;
        } else {
            // Lista com mais de um elemento
            inicio = inicio->prox;
            inicio->ant = NULL;
        }
        
        delete temp;
        tamanho--;
        cout << "Elemento " << elementoRemovido << " removido do inicio.\n";
    }

    // Remove elemento do final da lista
    void RemoverFimLD() {
        if (ListaVaziaLD()) {
            cout << "Lista vazia! Nada a remover.\n";
            return;
        }
        
        NO *temp = fim;
        int elementoRemovido = fim->info;
        
        if (inicio == fim) {
            // Lista com apenas um elemento
            inicio = fim = NULL;
        } else {
            // Lista com mais de um elemento
            fim = fim->ant;
            fim->prox = NULL;
        }
        
        delete temp;
        tamanho--;
        cout << "Elemento " << elementoRemovido << " removido do fim.\n";
    }

    // Remove elemento especifico da lista
    void RemoverElementoLD(int k) {
        if (ListaVaziaLD()) {
            cout << "Lista vazia! Nada a remover.\n";
            return;
        }
        
        if (!Buscar(k)) {
            cout << "Elemento " << k << " nao encontrado na lista.\n";
            return;
        }
        
        NO *atual = inicio;
        
        // Encontra o elemento a ser removido
        while (atual != NULL && atual->info != k) {
            atual = atual->prox;
        }
        
        if (atual == inicio) {
            // Remove do inicio
            RemoverInicioLD();
        } else if (atual == fim) {
            // Remove do fim
            RemoverFimLD();
        } else {
            // Remove do meio da lista
            atual->ant->prox = atual->prox;
            atual->prox->ant = atual->ant;
            cout << "Elemento " << k << " removido do meio da lista.\n";
            delete atual;
            tamanho--;
        }
    }

    // Imprime a lista do inicio ao fim e vice-versa
    void Imprimir() {
        if (ListaVaziaLD()) {
            cout << "Lista vazia!\n";
            return;
        }
        
        // Imprime do inicio para o fim
        NO *atual = inicio;
        cout << "Lista (inicio -> fim): ";
        while (atual != NULL) {
            cout << atual->info << " ";
            atual = atual->prox;
        }
        cout << endl;
        
        // Imprime do fim para o inicio (para verificar encadeamento duplo)
        atual = fim;
        cout << "Lista (fim -> inicio): ";
        while (atual != NULL) {
            cout << atual->info << " ";
            atual = atual->ant;
        }
        cout << endl;
    }

    // Retorna o tamanho atual da lista
    int GetTamanho() { 
        return tamanho; 
    }

    // Destrutor: libera toda a memoria alocada
    ~ListaDupla() {
        NO *atual = inicio;
        while (atual != NULL) {
            NO *temp = atual;
            atual = atual->prox;
            delete temp;
        }
    }
};

// Funcao para exibir o menu de opcoes
void ExibirMenu() {
    cout << "\n=== MENU LISTA DUPLAMENTE ENCADEADA ===" << endl;
    cout << "1. Inserir elemento no inicio" << endl;
    cout << "2. Inserir elemento no fim" << endl;
    cout << "3. Remover elemento do inicio" << endl;
    cout << "4. Remover elemento do fim" << endl;
    cout << "5. Remover elemento especifico" << endl;
    cout << "6. Imprimir lista" << endl;
    cout << "7. Verificar se lista esta vazia" << endl;
    cout << "8. Obter tamanho da lista" << endl;
    cout << "9. Buscar elemento na lista" << endl;
    cout << "0. Sair" << endl;
    cout << "=======================================" << endl;
    cout << "Escolha uma opcao: ";
}

// Funcao principal com menu interativo
int main() {
    ListaDupla lista;
    int opcao, elemento;
    
    do {
        ExibirMenu();
        cin >> opcao;
        
        switch (opcao) {
            case 1:
                cout << "Digite o elemento a ser inserido no inicio: ";
                cin >> elemento;
                lista.InserirInicioLD(elemento);
                break;
                
            case 2:
                cout << "Digite o elemento a ser inserido no fim: ";
                cin >> elemento;
                lista.InserirFimLD(elemento);
                break;
                
            case 3:
                lista.RemoverInicioLD();
                break;
                
            case 4:
                lista.RemoverFimLD();
                break;
                
            case 5:
                cout << "Digite o elemento a ser removido: ";
                cin >> elemento;
                lista.RemoverElementoLD(elemento);
                break;
                
            case 6:
                cout << "\n--- Conteudo da Lista ---" << endl;
                lista.Imprimir();
                break;
                
            case 7:
                if (lista.ListaVaziaLD()) {
                    cout << "A lista esta vazia." << endl;
                } else {
                    cout << "A lista nao esta vazia." << endl;
                }
                break;
                
            case 8:
                cout << "Tamanho da lista: " << lista.GetTamanho() << " elementos." << endl;
                break;
                
            case 9:
                cout << "Digite o elemento a ser buscado: ";
                cin >> elemento;
                if (lista.Buscar(elemento)) {
                    cout << "Elemento " << elemento << " encontrado na lista." << endl;
                } else {
                    cout << "Elemento " << elemento << " nao encontrado na lista." << endl;
                }
                break;
                
            case 0:
                cout << "Saindo do programa..." << endl;
                break;
                
            default:
                cout << "Opcao invalida! Tente novamente." << endl;
        }
        
        // Pausa para visualizar resultados
        if (opcao != 0) {
            cout << "\nPressione Enter para continuar...";
            cin.ignore();
            cin.get();
        }
        
    } while (opcao != 0);
    
    return 0;
}