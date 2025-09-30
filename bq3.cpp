#include <iostream>
using namespace std;

// DefiniçAo da estrutura de um no da fila
typedef struct Reg {
    int infor;        // InformaçAo armazenada no no
    Reg *prox;        // Ponteiro para o proximo elemento
} No;

// DefiniçAo da estrutura da fila
typedef struct TipoFila {
    No *inicio;       // Ponteiro para o inicio da fila
    No *fim;          // Ponteiro para o fim da fila
    int tamanho;      // Quantidade de elementos na fila
} Fila;

// a) Criar fila vazia
Fila* CriarFila() {
    Fila *f = new Fila;           // Aloca memoria para a fila
    f->inicio = f->fim = NULL;    // Inicializa ponteiros como NULL
    f->tamanho = 0;               // Inicializa tamanho como 0
    return f;
}

// a) Inserir elemento na fila
void InserirFila(Fila *f, int valor) {
    No *novo = new No;            // Cria novo no
    novo->infor = valor;          // Atribui o valor
    novo->prox = NULL;            // Novo no sera o último
    
    if (f->tamanho == 0) {
        // Se fila vazia, novo no e tanto inicio quanto fim
        f->inicio = f->fim = novo;
    } else {
        // Se nAo vazia, adiciona apos o último elemento
        f->fim->prox = novo;
        f->fim = novo;
    }
    f->tamanho++;                 // Incrementa o tamanho
    cout << "Elemento " << valor << " inserido com sucesso!\n";
}

// b) Excluir elemento da fila
int ExcluirFila(Fila *f) {
    if (f->tamanho == 0) {
        cout << "Fila vazia! Nada a remover.\n";
        return -1;
    }
    
    No *temp = f->inicio;         // Salva referencia ao primeiro elemento
    int valor = temp->infor;      // Salva o valor a ser retornado
    f->inicio = f->inicio->prox;  // Atualiza o inicio para o proximo
    delete temp;                  // Libera memoria do no removido
    f->tamanho--;                 // Decrementa o tamanho
    
    // Se ficou vazia, atualiza o ponteiro fim tambem
    if (f->tamanho == 0) {
        f->fim = NULL;
    }
    
    cout << "Elemento " << valor << " removido com sucesso!\n";
    return valor;
}

// c) Listar conteúdo da fila
void ListarFila(Fila *f) {
    if (f->tamanho == 0) {
        cout << "Fila vazia!\n";
        return;
    }
    
    No *atual = f->inicio;
    cout << "\n=== CONTEUDO DA FILA ===\n";
    cout << "Tamanho: " << f->tamanho << endl;
    cout << "Inicio: " << f->inicio->infor << endl;
    cout << "Fim: " << f->fim->infor << endl;
    cout << "Elementos: ";
    
    while (atual != NULL) {
        cout << atual->infor;
        if (atual->prox != NULL) cout << " -> ";
        atual = atual->prox;
    }
    cout << " -> NULL\n";
}

// d) Verificar se elemento esta na fila
bool BuscarFila(Fila *f, int valor) {
    No *atual = f->inicio;
    int posicao = 1;
    
    while (atual != NULL) {
        if (atual->infor == valor) {
            cout << "Elemento " << valor << " encontrado na posicao " << posicao << "!\n";
            return true;
        }
        atual = atual->prox;
        posicao++;
    }
    cout << "Elemento " << valor << " nao encontrado na fila.\n";
    return false;
}

// e) Consultar primeiro elemento (sem remover)
void ConsultarInicio(Fila *f) {
    if (f->tamanho == 0) {
        cout << "Fila vazia! Nao ha primeiro elemento.\n";
    } else {
        cout << "Primeiro elemento: " << f->inicio->infor << endl;
    }
}

// f) Consultar tamanho da fila
void ConsultarTamanho(Fila *f) {
    cout << "Tamanho da fila: " << f->tamanho << " elementos\n";
}

// g) Verificar se fila esta vazia
void VerificarVazia(Fila *f) {
    if (f->tamanho == 0) {
        cout << "A fila esta VAZIA.\n";
    } else {
        cout << "A fila NAO esta vazia. Contem " << f->tamanho << " elementos.\n";
    }
}

// h) Limpar toda a fila (esvaziar)
void LimparFila(Fila *f) {
    if (f->tamanho == 0) {
        cout << "Fila ja esta vazia!\n";
        return;
    }
    
    int contador = 0;
    while (f->tamanho > 0) {
        ExcluirFila(f);
        contador++;
    }
    cout << "Fila limpa! " << contador << " elementos removidos.\n";
}

// FunçAo para exibir o menu
void ExibirMenu() {
    cout << "\n========== MENU DA FILA ==========\n";
    cout << "1. Inserir elemento\n";
    cout << "2. Remover elemento\n";
    cout << "3. Listar elementos\n";
    cout << "4. Buscar elemento\n";
    cout << "5. Consultar primeiro elemento\n";
    cout << "6. Consultar tamanho\n";
    cout << "7. Verificar se esta vazia\n";
    cout << "8. Limpar fila\n";
    cout << "9. Sair\n";
    cout << "==================================\n";
    cout << "Escolha uma opcao: ";
}

// FunçAo principal com menu interativo
int main() {
    Fila *fila = CriarFila();  // Cria a fila inicial
    int opcao, valor;
    
    do {
        ExibirMenu();
        cin >> opcao;
        
        switch (opcao) {
            case 1:  // Inserir elemento
                cout << "Digite o valor a ser inserido: ";
                cin >> valor;
                InserirFila(fila, valor);
                break;
                
            case 2:  // Remover elemento
                ExcluirFila(fila);
                break;
                
            case 3:  // Listar elementos
                ListarFila(fila);
                break;
                
            case 4:  // Buscar elemento
                cout << "Digite o valor a ser buscado: ";
                cin >> valor;
                BuscarFila(fila, valor);
                break;
                
            case 5:  // Consultar primeiro elemento
                ConsultarInicio(fila);
                break;
                
            case 6:  // Consultar tamanho
                ConsultarTamanho(fila);
                break;
                
            case 7:  // Verificar se esta vazia
                VerificarVazia(fila);
                break;
                
            case 8:  // Limpar fila
                LimparFila(fila);
                break;
                
            case 9:  // Sair
                cout << "Limpando fila antes de sair...\n";
                LimparFila(fila);
                delete fila;
                cout << "Programa encerrado!!!\n";
                break;
                
            default:
                cout << "Opcao invalida! Tente novamente.\n";
        }
        
        // Pausa para visualizar resultados
        if (opcao != 9) {
            cout << "\nPressione Enter para continuar...";
            cin.ignore();
            cin.get();
        }
        
    } while (opcao != 9);
    
    return 0;
}