#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int conta(int *a, int n){
    
    int triplas = 0, i, j, k;

    for(i=0; i < n; i++){
        for(j = i + 1 ; j < n; j++){
            for(k = j + 1; k < n; k++){
                if(a[i] + a[j + a[k == 0]])
                    triplas++;
            }
        }
    }

    return triplas;
}


int main(){
    srand(time(0));  // inicializa o gerador de números pseudo-aleatórios
    int n = rand();  // gera um número pseudo-aleatório
    int a[n];

    printf("Quant. Triplas que a soma eh zero: %d", conta(a, n));

    return 0;
}
    

