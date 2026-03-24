#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000

int maximo(int v[])
{
    int max = v[0], i;

    for(i = 1; i < N; i++)
    {
        if(max < v[i])
        {
            max = v[i];
        }
    }

    return max;
}

int main()
{
    srand(time(0));  // inicializa o gerador de números pseudo-aleatórios
    //int n = rand();  // gera um número pseudo-aleatório
    int v[N], max, i;

    for (i = 0; i < N; i++)
    {
        /* gerando valores aleatórios entre zero e 100 */
        v[i] = rand() % 1000;

    }

    max = maximo(v);
    printf("Maior elemento: %d", max);

    return 0;
}
