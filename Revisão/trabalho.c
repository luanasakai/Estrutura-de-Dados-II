#include <stdio.h>
#include <string.h>
#define TF 50

typedef struct {
    char placa[10];
} Carro;

typedef struct {
    Carro vetor[TF];
    int n;
} Lista;

typedef struct {
    Carro vetor[TF];
    int topo;
} Pilha;

typedef struct {
    Carro vetor[TF];
    int inicio, fim;
} Fila;

void inicializar_lista(Lista *lista) {
    lista->n = -1;
}

int lista_cheia(Lista *lista) {
    return lista->n + 1 == TF;
}

int lista_vazia(Lista *lista) {
    return lista->n == -1;
}

void inserir_ordenado(Lista *lista, Carro carro) {
    if (lista_cheia(lista)) {
        printf("\n Lista cheia!\n");
        return;
    }
    
    int i = lista->n;
    while (i >= 0 && strcmp(lista->vetor[i].placa, carro.placa) > 0) {
        lista->vetor[i+1] = lista->vetor[i];
        i--;
    }
    lista->vetor[i+1] = carro;
    lista->n++;

    printf("\n Carro estacionado!");
}

int buscar_lista(Lista *lista, char placa[]) {
    for (int i = 0; i <= lista->n; i++) {
        if (strcmp(lista->vetor[i].placa, placa) == 0) {
            return i;
        }
    }
    return -1;
}

void remover_lista(Lista *lista, char placa[]) {
    int pos = buscar_lista(lista, placa);
    if (pos == -1) {
        printf("\n Carro nao encontrado!\n");
        return;
    }
    
    for (int i = pos; i < lista->n; i++) {
        lista->vetor[i] = lista->vetor[i+1];
    }
    lista->n--;
}

void exibir_lista(Lista *lista) {
    if (lista_vazia(lista)) {
        printf("\n Lista vazia!\n");
        return;
    }
    
    printf("\n Estacionamento (Lista):\n");
    for (int i = 0; i <= lista->n; i++) {
        printf("[%s] ", lista->vetor[i].placa);
    }
    printf("\n");
}

void inicializar_pilha(Pilha *pilha) {
    pilha->topo = -1;
}

int pilha_cheia(Pilha *pilha) {
    return pilha->topo + 1 == TF;
}

int pilha_vazia(Pilha *pilha) {
    return pilha->topo == -1;
}

void empilhar(Pilha *pilha, Carro carro) {
    if (pilha_cheia(pilha)) {
        printf("\n Pilha cheia!\n");
        return;
    }
    pilha->vetor[++pilha->topo] = carro;

    printf("\n Carro estacionado!");
}

Carro desempilhar(Pilha *pilha) {
    Carro vazio = {""};
    if (pilha_vazia(pilha)) {
        return vazio;
    }
    return pilha->vetor[pilha->topo--];
}

void exibir_pilha(Pilha *pilha) {
    if (pilha_vazia(pilha)) {
        printf("\n Pilha vazia!\n");
        return;
    }
    
    printf("\n Estacionamento (Pilha):\n");
    for (int i = pilha->topo; i >= 0; i--) {
        printf("\n [%s] ", pilha->vetor[i].placa);
    }
    printf("\n");
}

void inicializar_fila(Fila *fila) {
    fila->inicio = 0;
    fila->fim = -1;
}

int fila_cheia(Fila *fila) {
    return (fila->fim + 1) % TF == fila->inicio && fila->fim != -1;
}

int fila_vazia(Fila *fila) {
    return fila->fim == -1;
}

void enfileirar(Fila *fila, Carro carro) {
    if (fila_cheia(fila)) {
        printf("\n Fila cheia!\n");
        return;
    }
    fila->fim = (fila->fim + 1) % TF;
    fila->vetor[fila->fim] = carro;

    printf("\n Carro estacionado!");
}

Carro desenfileirar(Fila *fila) {
    Carro vazio = {""};
    if (fila_vazia(fila)) {
        return vazio;
    }
    Carro carro = fila->vetor[fila->inicio];
    if (fila->inicio == fila->fim) {
        fila->inicio = 0;
        fila->fim = -1;
    } else {
        fila->inicio = (fila->inicio + 1) % TF;
    }
    return carro;
}

void exibir_fila(Fila *fila) {
    if (fila_vazia(fila)) {
        printf("\n Fila vazia!\n");
        return;
    }
    
    printf("\n Estacionamento (Fila):\n");
    int i = fila->inicio;
    while (i != fila->fim) {
        printf("[%s] ", fila->vetor[i].placa);
        i = (i + 1) % TF;
    }
    printf("[%s] ", fila->vetor[i].placa);
    printf("\n");
}

Carro ler_carro() {
    Carro carro;
    printf("\n Digite a placa do carro: ");
    scanf("%s", carro.placa);
    return carro;
}

void menu_lista(Lista *lista) {
    int op;
    char placa[10];
    
    do {
        printf("\n ======= [MENU LISTA] ======= ");
        printf("\n[1] - Estacionar carro");
        printf("\n[2] - Retirar carro");
        printf("\n[3] - Verificar carro");
        printf("\n[4] - Exibir estacionamento");
        printf("\n[0] - Voltar");
        printf("\n ============================== ");
        printf("\n A seguir, insira uma opção: ");
        scanf("%d", &op);
        
        switch(op) {
            case 1:
                inserir_ordenado(lista, ler_carro());
                break;
            case 2:
                exibir_lista(lista);
                printf("\n Insira a placa do carro a ser retirado: ");
                scanf("%s", placa);
                remover_lista(lista, placa);
                break;
            case 3:
                printf("\n Insira a placa do carro a ser verificado: ");
                scanf("%s", placa);
                if (buscar_lista(lista, placa) != -1) {
                    printf("\n Carro encontrado no estacionamento!\n");
                } else {
                    printf("\n Carro nao encontrado!\n");
                }
                break;
            case 4:
                exibir_lista(lista);
                break;
        }
    } while (op != 0);
}

void menu_pilha(Pilha *principal, Pilha *secundaria) {
    int op;
    char placa[10];
    Carro carro;
    
    do {
        printf("\n ======= [MENU PILHA] ======= ");
        printf("\n[1] - Estacionar carro");
        printf("\n[2] - Retirar carro");
        printf("\n[3] - Verificar carro");
        printf("\n[4] - Exibir estacionamento");
        printf("\n[0] - Voltar");
        printf("\n ============================== ");
        printf("\n A seguir, insira uma opção: ");
        scanf("%d", &op);
        
        switch(op) {
            case 1:
                empilhar(principal, ler_carro());
                break;
            case 2:
                exibir_pilha(principal);
                printf("\n Insira a placa do carro a ser retirado: ");
                scanf("%s", placa);
                
                while (!pilha_vazia(principal)) {
                    carro = desempilhar(principal);
                    if (strcmp(carro.placa, placa) == 0) {
                        printf("\n Carro retirado com sucesso!\n");
                        break;
                    }
                    empilhar(secundaria, carro);
                }
                
                while (!pilha_vazia(secundaria)) {
                    empilhar(principal, desempilhar(secundaria));
                }
                
                if (strcmp(carro.placa, placa) != 0) {
                    printf("\n Carro nao encontrado!\n");
                }
                break;
            case 3:
                printf("\n Insira a placa do carro a ser verificado: ");
                scanf("%s", placa);
                
                int encontrado = 0;
                while (!pilha_vazia(principal)) {
                    carro = desempilhar(principal);
                    if (strcmp(carro.placa, placa) == 0) {
                        encontrado = 1;
                    }
                    empilhar(secundaria, carro);
                }
                
                while (!pilha_vazia(secundaria)) {
                    empilhar(principal, desempilhar(secundaria));
                }
                
                if (encontrado) {
                    printf("\n Carro encontrado no estacionamento!\n");
                } else {
                    printf("\n Carro nao encontrado!\n");
                }
                break;
            case 4:
                exibir_pilha(principal);
                break;
        }
    } while (op != 0);
}

void menu_fila(Fila *fila) {
    int op;
    char placa[10];
    Carro carro;
    
    do {
        printf("\n ======= [MENU FILA] ======= ");
        printf("\n[1] - Estacionar carro");
        printf("\n[2] - Retirar carro");
        printf("\n[3] - Verificar carro");
        printf("\n[4] - Exibir estacionamento");
        printf("\n[0] - Voltar");
        printf("\n ============================== ");
        printf("\n A seguir, insira uma opção: ");
        scanf("%d", &op);
        
        switch(op) {
            case 1:
                enfileirar(fila, ler_carro());
                break;
            case 2:
                exibir_fila(fila);
                printf("\n Insira a placa do carro a ser retirado: ");
                scanf("%s", placa);
                
                int encontrado = 0;
                int tamanho = fila_vazia(fila) ? 0 : (fila->fim >= fila->inicio ? fila->fim - fila->inicio + 1 : TF - fila->inicio + fila->fim + 1);
                
                for (int i = 0; i < tamanho; i++) {
                    carro = desenfileirar(fila);
                    if (strcmp(carro.placa, placa) == 0) {
                        printf("\n Carro retirado com sucesso!\n");
                        encontrado = 1;
                    } else {
                        enfileirar(fila, carro);
                    }
                }
                
                if (!encontrado) {
                    printf("\n Carro nao encontrado!\n");
                }
                break;
            case 3:
                printf("\n Digite a placa do carro a ser verificado: ");
                scanf("%s", placa);
                
                encontrado = 0;
                tamanho = fila_vazia(fila) ? 0 : (fila->fim >= fila->inicio ? fila->fim - fila->inicio + 1 : TF - fila->inicio + fila->fim + 1);
                
                for (int i = 0; i < tamanho; i++) {
                    carro = desenfileirar(fila);
                    if (strcmp(carro.placa, placa) == 0) {
                        encontrado = 1;
                    }
                    enfileirar(fila, carro);
                }
                
                if (encontrado) {
                    printf("\n Carro encontrado no estacionamento!\n");
                } else {
                    printf("\n Carro nao encontrado!\n");
                }
                break;
            case 4:
                exibir_fila(fila);
                break;
        }
    } while (op != 0);
}

int main() {
    int op;
    Lista lista;
    Pilha principal, secundaria;
    Fila fila;
    
    inicializar_lista(&lista);
    inicializar_pilha(&principal);
    inicializar_pilha(&secundaria);
    inicializar_fila(&fila);
    
    do {
        printf("\n ======= [MENU PRINCIPAL] ======= ");
        printf("\n[1] - Usar Lista");
        printf("\n[2] - Usar Pilha");
        printf("\n[3] - Usar Fila");
        printf("\n[0] - Sair");
        printf("\n ============================== ");
        printf("\n A seguir, insira uma qual metodo deseja utilizar: ");
        scanf("%d", &op);
        
        switch(op) {
            case 1:
                menu_lista(&lista);
                break;
            case 2:
                menu_pilha(&principal, &secundaria);
                break;
            case 3:
                menu_fila(&fila);
                break;
        }
    } while (op != 0);
    
    return 0;
}