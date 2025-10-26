
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


typedef struct {
    char tipo;  // Tipo da peça ('I', 'O', 'T', 'L')
    int id;     // Identificador único da peça
} Peca;


#define TAMANHO_FILA 5
#define TAMANHO_PILHA 3


int proximo_id = 0;


Peca gerarPeca() {
    Peca nova_peca;
    char tipos[] = {'I', 'O', 'T', 'L'};
    nova_peca.tipo = tipos[rand() % 4];  // Escolhe um tipo aleatório
    nova_peca.id = proximo_id++;         // Atribui ID único e incrementa
    return nova_peca;
}

// Estrutura para a fila circular
typedef struct {
    Peca pecas[TAMANHO_FILA];
    int frente;  // Índice da frente da fila
    int tras;    // Índice do final da fila
    int tamanho; // Número atual de elementos
} Fila;

// Função para inicializar a fila
void inicializarFila(Fila *fila) {
    fila->frente = 0;
    fila->tras = -1;
    fila->tamanho = 0;
    // Preenche a fila com peças iniciais
    for (int i = 0; i < TAMANHO_FILA; i++) {
        fila->pecas[i] = gerarPeca();
        fila->tras = (fila->tras + 1) % TAMANHO_FILA;
        fila->tamanho++;
    }
}

// Função para adicionar uma peça ao final da fila (enqueue)
void enqueue(Fila *fila, Peca peca) {
    if (fila->tamanho < TAMANHO_FILA) {
        fila->tras = (fila->tras + 1) % TAMANHO_FILA;
        fila->pecas[fila->tras] = peca;
        fila->tamanho++;
    }
}

// Função para remover uma peça da frente da fila (dequeue)
Peca dequeue(Fila *fila) {
    Peca peca_removida = fila->pecas[fila->frente];
    fila->frente = (fila->frente + 1) % TAMANHO_FILA;
    fila->tamanho--;
    return peca_removida;
}

// Função para obter a peça da frente sem removê-la
Peca frenteFila(Fila *fila) {
    return fila->pecas[fila->frente];
}

// Estrutura para a pilha
typedef struct {
    Peca pecas[TAMANHO_PILHA];
    int topo;  // Índice do topo da pilha (-1 se vazia)
} Pilha;

// Função para inicializar a pilha
void inicializarPilha(Pilha *pilha) {
    pilha->topo = -1;
}

// Função para verificar se a pilha está cheia
int pilhaCheia(Pilha *pilha) {
    return pilha->topo == TAMANHO_PILHA - 1;
}

// Função para verificar se a pilha está vazia
int pilhaVazia(Pilha *pilha) {
    return pilha->topo == -1;
}

// Função para empilhar uma peça (push)
void push(Pilha *pilha, Peca peca) {
    if (!pilhaCheia(pilha)) {
        pilha->topo++;
        pilha->pecas[pilha->topo] = peca;
    }
}

// Função para desempilhar uma peça (pop)
Peca pop(Pilha *pilha) {
    if (!pilhaVazia(pilha)) {
        Peca peca_removida = pilha->pecas[pilha->topo];
        pilha->topo--;
        return peca_removida;
    }
    // Retorna uma peça inválida se a pilha estiver vazia (não deve acontecer)
    Peca invalida = {'\0', -1};
    return invalida;
}

// Função para exibir o estado atual da fila e pilha
void exibirEstado(Fila *fila, Pilha *pilha) {
    printf("\nEstado atual:\n");
    printf("Fila de pecas\t");
    int i = fila->frente;
    for (int count = 0; count < fila->tamanho; count++) {
        printf("[%c %d] ", fila->pecas[i].tipo, fila->pecas[i].id);
        i = (i + 1) % TAMANHO_FILA;
    }
    printf("\nPilha de reserva\t(Topo -> Base): ");
    for (int j = pilha->topo; j >= 0; j--) {
        printf("[%c %d] ", pilha->pecas[j].tipo, pilha->pecas[j].id);
    }
    printf("\n\n");
}

// Função principal
int main() {
    srand(time(NULL));  // Inicializa o gerador de números aleatórios

    Fila fila;
    Pilha pilha;

    inicializarFila(&fila);
    inicializarPilha(&pilha);

    int opcao;
    do {
        exibirEstado(&fila, &pilha);

        printf("Opcoes de Acao:\n");
        printf("1\tJogar peca\n");
        printf("2\tReservar peca\n");
        printf("3\tUsar peca reservada\n");
        printf("0\tSair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:  // Jogar peça: remove da frente da fila
                if (fila.tamanho > 0) {
                    dequeue(&fila);
                    // Adiciona uma nova peça ao final da fila
                    enqueue(&fila, gerarPeca());
                } else {
                    printf("Erro: Fila vazia!\n");
                }
                break;
            case 2:  // Reservar peça: move da frente da fila para o topo da pilha
                if (fila.tamanho > 0 && !pilhaCheia(&pilha)) {
                    Peca peca = dequeue(&fila);
                    push(&pilha, peca);
                    // Adiciona uma nova peça ao final da fila
                    enqueue(&fila, gerarPeca());
                } else if (pilhaCheia(&pilha)) {
                    printf("Erro: Pilha de reserva cheia!\n");
                } else {
                    printf("Erro: Fila vazia!\n");
                }
                break;
            case 3:  // Usar peça reservada: remove do topo da pilha
                if (!pilhaVazia(&pilha)) {
                    pop(&pilha);
                    // Não adiciona nova peça à fila aqui, pois a reserva não gera novas peças
                } else {
                    printf("Erro: Pilha de reserva vazia!\n");
                }
                break;
            case 0:
                printf("Saindo do programa...\n");
                break;
            default:
                printf("Opcao invalida!\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}
