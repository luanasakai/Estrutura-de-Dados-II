#include <stdio.h>
#include <string.h>

#define MAX_NOMES 20
#define MAX_STR 50
#define MAX_ALUNOS 20

typedef struct Aluno{
    char nome[MAX_STR];
    float nota;
} ALUNO;

void insertion_sort_string(char arr[][MAX_STR], int n) {
    for (int i = 1; i < n; i++) {
        char chave[MAX_STR];
        strcpy(chave, arr[i]);
        int j = i - 1;
        while (j >= 0 && strcmp(arr[j], chave) > 0) {
            strcpy(arr[j + 1], arr[j]);
            j--;
        }
        strcpy(arr[j + 1], chave);
    }
}

void selection_sort_string(char arr[][MAX_STR], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            if (strcmp(arr[j], arr[min]) < 0)
                min = j;
        }
        if (min != i) {
            char temp[MAX_STR];
            strcpy(temp, arr[i]);
            strcpy(arr[i], arr[min]);
            strcpy(arr[min], temp);
        }
    }
}

int busca_binaria_string(char arr[][MAX_STR], int n, char *chave) {
    int inicio = 0, fim = n - 1;
    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;
        int cmp = strcmp(arr[meio], chave);
        if (cmp == 0)
            return meio;
        else if (cmp < 0)
            inicio = meio + 1;
        else
            fim = meio - 1;
    }
    return -1;
}

void shell_sort_alunos(ALUNO arr[], int n) {
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            ALUNO temp = arr[i];
            int j;
            for (j = i; j >= gap && arr[j - gap].nota < temp.nota; j -= gap) {
                arr[j] = arr[j - gap];
            }
            arr[j] = temp;
        }
    }
}

int busca_binaria_alunos(ALUNO arr[], int n, char *nome) {
    int inicio = 0, fim = n - 1;
    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;
        int cmp = strcmp(arr[meio].nome, nome);
        if (cmp == 0)
            return meio;
        else if (cmp < 0)
            inicio = meio + 1;
        else
            fim = meio - 1;
    }
    return -1;
}

int ler_quantidade_nomes(){
    int qtdNomes=0;
    do{
        printf("\n Quantos nomes deseja inserir? (max %d): ", MAX_NOMES);
        scanf("%d", &qtdNomes);
        getchar();

        if(!(qtdNomes <= MAX_NOMES && qtdNomes > 0))
             printf("\n Quantidade invalida! Maximo permitido: %d\n", MAX_NOMES);

    }while(!(qtdNomes <= MAX_NOMES && qtdNomes > 0));

    return qtdNomes;
}

void imprimir_nomes_ordenados(char nomes[][MAX_STR], int qtdNomes){
    int i;

    for (i = 0; i < qtdNomes; i++)
        printf("\n %s\n", i + 1, nomes[i]);
}

void ler_nomes(char nomes[][MAX_STR], int qtdNomes) {

    for (int i = 0; i < qtdNomes; i++){
        printf("\n [%d]/[%d] - Nome: ", i + 1, qtdNomes);
        fgets(nomes[i], MAX_STR, stdin);
        nomes[i][strcspn(nomes[i], "\n")] = 0;
    }
}

void ler_nome_aluno_busca(char busca[]){

    printf("\n =========== [BUSCA BINARIA] ============= \n");
    printf("\n Insira o nome que deseja buscar: ");
    fgets(busca, MAX_STR, stdin);
    busca[strcspn(busca, "\n")] = 0;
}

int ler_quantidade_aluno(){
    int qtdAlunos=0;
    do{
        printf("\n Quantos alunos deseja inserir? (max %d): ", MAX_ALUNOS);
        scanf("%d", &qtdAlunos);
        getchar();

        if(!(qtdAlunos <= MAX_ALUNOS && qtdAlunos > 0))
             printf("\n Quantidade invalida! Maximo permitido: %d\n", MAX_ALUNOS);

    }while(!(qtdAlunos <= MAX_ALUNOS && qtdAlunos > 0));

    return qtdAlunos;
}

void imprimir_aluno_nota_decrescente(ALUNO alunos[], int qtdAlunos){
    printf("\n Alunos ordenados por nota decrescente: \n");
    for (int i = 0; i < qtdAlunos; i++){
        printf("\n %s - %.2f\n", alunos[i].nome, alunos[i].nota);
    }
}

void ler_alunos(ALUNO alunos[], int qtdAlunos) {
    int i;
    printf("\n =========== [DADOS DE ALUNOS] ============= \n");
    for (i = 0; i < qtdAlunos ; i++) {
        printf("\n ALUNO: [%d]/[%d]", i + 1, qtdAlunos);
        printf("\n Nome: ");
        fgets(alunos[i].nome, MAX_STR, stdin);
        alunos[i].nome[strcspn(alunos[i].nome, "\n")] = 0;

        printf(" Nota: ");
        scanf("%f", &alunos[i].nota);
        getchar();
    }
    printf("\n ========================================== \n");
}

int main() {
    ALUNO alunos[MAX_ALUNOS];
    char nomes[MAX_NOMES][MAX_STR];
    char busca[MAX_STR];
    int qtdNomes=0, qtdAlunos=0, pos,opcao;

    do {
        printf("\n =========================================== [MENU] ===========================================");
        printf("\n [1] - Ordenar lista de strings com Insertion Sort");
        printf("\n [2] - Ler 20 nomes, ordenar com Selection Sort, e buscar com Busca Binaria");
        printf("\n [3] - Ordenar lista de alunos, por nota, com Shell Sort e buscar aluno com Busca Binaria");
        printf("\n\n [0] - Sair");
        printf("\n ============================================================================================= \n");
        printf("\n Insira uma opcao: ");
        scanf("%d", &opcao);

        getchar();

        switch (opcao) {
            case 1:
                qtdNomes = ler_quantidade_nomes();
                ler_nomes(nomes, qtdNomes);

                insertion_sort_string(nomes, qtdNomes);

                printf("\n =========== [INSERTION SORT] ============= \n");
                imprimir_nomes_ordenados(nomes, qtdNomes);
                printf("\n ========================================== \n");
                break;

            case 2:
                qtdNomes = MAX_NOMES;
                ler_nomes(nomes, qtdNomes);

                selection_sort_string(nomes, qtdNomes);

                printf("\n =========== [SELECTION SORT] ============= \n");
                imprimir_nomes_ordenados(nomes, qtdNomes);
                printf("\n ========================================== \n");


                ler_nome_aluno_busca(busca);
                pos = busca_binaria_string(nomes, qtdNomes, busca);
                if (pos != -1){
                    printf("\n Nome encontrado na posicao %d.\n", pos);
                    printf("\n ========================================== \n");
                }else{
                    printf("\n Nome nao encontrado.\n");
                    printf("\n ========================================== \n");
                }
                break;

            case 3:
                qtdAlunos = ler_quantidade_aluno();
                ler_alunos(alunos, qtdAlunos);

                shell_sort_alunos(alunos, qtdAlunos);

                imprimir_aluno_nota_decrescente(alunos, qtdAlunos);

                ler_nome_aluno_busca(busca);
                pos = busca_binaria_alunos(alunos, qtdAlunos, busca);
                if (pos != -1){
                    printf("\n Aluno encontrado: %s - %.2f\n", alunos[pos].nome, alunos[pos].nota);
                    printf("\n ========================================== \n");
                }else{
                    printf("\n Aluno nao encontrado\n");
                    printf("\n ========================================== \n");
                }
                break;

            case 0:
                printf("\n Saindo...\n");
                break;

            default:
                printf("\n Opcao invalida!\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}
