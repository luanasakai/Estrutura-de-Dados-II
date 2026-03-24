#include <stdio.h>

#define TF 10


/*Selection Sort is a comparison-based sorting algorithm. 
It sorts an array by repeatedly selecting the smallest (or largest) 
element from the unsorted portion and swapping it with the first unsorted element. 
This process continues until the entire array is sorted.

1 -First we find the smallest element and swap it with the first element. 
   This way we get the smallest element at its correct position.

2 -Then we find the smallest among remaining elements (or second smallest) and swap it with the second element.

3 -We keep doing this until we get all elements moved to correct position. */

void selection_sort(int v[]){
    int i, j, steps=0, min_idx, small=0;

    for(i=0; i < (TF - 1); i++){

        // Assume the current position holds
        // the minimum element
        min_idx =  i;

        // Iterate through the unsorted portion
        // to find the actual minimum
        for (j = i + 1; j < TF; j++) {
            if (v[j] < v[min_idx]) {
              
                // Update min_idx if a smaller element is found
                min_idx = j;
            }
        }

        //implements the smaller element in the right position
        small = v[min_idx];
        v[i] = small;

        /*// Move minimum element to its
        // correct position
        int temp = arr[i];
        arr[i] = arr[min_idx];
        arr[min_idx] = temp;*/

    }
}

void imprimir_tentativas(int tentativa){

    printf("\n %d tentativas para achar o valor desejado.", tentativa);
}

int busca_binaria(int v[], int chave){
    int meio=0, encontrou=0, inicio=0, fim=TF-1, cont=0;

    while(inicio <= fim){

        meio = (inicio+fim)/2;
        cont++;

        if(v[meio] == chave){

            encontrou = meio;

        }else if(v[meio] < chave){

            /*fim recebe (meio - 1), para ter um novo valor de meio a esquerda*/
            fim = meio - 1;

        }else{

            /*inicio recebe (meio + 1), para ter um novo valor de meio a direita*/
            inicio = meio + 1;
        }
    }

    if(encontrou != -1)
        imprimir_tentativas(cont);

    return encontrou;
}

int busca_sequencial(int v[], int n){
    int i, encontrou=-1, cont=0;

    for(i=0; i < TF; i++){
        cont++;
        if(v[i] == n || v[i] > n){
            encontrou = v[i];
            i = TF;
        }
    }

    if(encontrou != -1)
        imprimir_tentativas(cont);
    return encontrou;
}

int busca_exaustiva(int v[], int n){
    int i, encontrou=-1, cont=0;

    for(i=0; i < TF; i++){
        cont++;
        if(v[i] == n){
            encontrou = v[i];
            i = TF;
        }
    }

    if(encontrou != -1)
        imprimir_tentativas(cont);
    return encontrou;
}

void imprimir_vetor(int v[]){
    int i;

    printf("\n Vetor: ");
    for(i=0; i < TF; i++){
        printf(" %d ", v[i]);
    }
}

int ler_num(int v[]){
    int num;

    imprimir_vetor(v);
    printf("\n Insira o numero que deseja buscar: ");
    scanf("%d", &num);

    return num;
}

void main(){
    int v1[TF] = {1, 30, 200, 25, 47, 2, 15, 68, 77, 51};
    int v2[TF] = {2, 4, 6, 8, 10, 12, 14, 16, 18, 20};
    int v3[TF] = {1, 2, 4, 6, 10, 13, 19, 23, 39, 50};
    int be=0,bs=0,bb=0;

    selection_sort(v1);

    be = busca_exaustiva(v1, ler_num(v1));
    if(be != -1){
        printf("\n Busca Exaustiva: %d\n",be);
    }else{
        printf("\n O numero digitado nao faz parte do vetor.");
    }

    bs = busca_sequencial(v2, ler_num(v2));
    if(bs != -1){
        printf("\n Busca Sequencial: %d\n",bs);
    }else{
        printf("\n O numero digitado nao faz parte do vetor.");
    }

    bb = busca_binaria(v3,ler_num(v3));
    if(bb != -1){
        printf("\n Busca Binaria: %d\n", bb);
    }else{
        printf("\n O numero digitado nao faz parte do vetor.");
    }
}

