#include<stdio.h>
#include<stdlib.h>
#define val 7

// m to liczba wierszy a n liczba kolumn a k liczba pytan
int z, m, n, k;
int ***M;


int * dostep(int wiersz, int kolumna, int dzietn)
{
    return (*(*(M+dzietn)+wiersz)+kolumna);
}

// int dzietn;
// int * dostep(int wiersz, int kolumna)
// {
//     return (*(*(M+wiersz)+kolumna)+dzietn);
// }


void genSpref()
{
    for(int w = 1;w < m+1;w++)
        for(int k = 1;k < n+1;k++)
            for(int dzietn = 0; dzietn < 4;dzietn++)
                *dostep(w,k, dzietn) += *dostep(w-1,k,dzietn) + *dostep(w,k-1,dzietn) - *dostep(w-1,k-1,dzietn);
            // for(dzietn = 0; dzietn < 4;dzietn++)
            //     *dostep(w,k) += *dostep(w-1,k) + *dostep(w,k-1) - *dostep(w-1,k-1);
}

void swap(int *a, int * b)
{
    int tmp  = *a;
    *a = *b;
    *b = tmp;
}


void wypiszOdp(int x1, int y1, int x2, int y2)
{
    if(x1 > x2)
        swap(&x1, &x2);

    if(y1 > y2)
        swap(&y1, &y2);

    int min = -1, max;

    int iledzietn;

    for(int dzietn=0;dzietn < 4;dzietn++)
    // for(dzietn=0;dzietn < 4;dzietn++)
    {
        iledzietn = *dostep(x2, y2, dzietn) + *dostep(x1-1, y1-1, dzietn);
        iledzietn -= *dostep(x2, y1-1, dzietn) + *dostep(x1-1, y2, dzietn);
        // iledzietn = *dostep(x2, y2) + *dostep(x1-1, y1-1);
        // iledzietn -= *dostep(x2, y1-1) + *dostep(x1-1, y2);

        if(iledzietn > 0 && min == -1)
            min = dzietn;

        if(iledzietn > 0)
            max = dzietn;
    }

    printf("%d %d\n", min, max);
}

void zwolnijpamiec()
{
    for(int dziet = 0; dziet < 4; dziet++)
    {
        for(int w=0;w < m+1;w++)
            free(*(*(M+dziet)+w));
        free(*(M+dziet));
    }
    free(M);
}

int main()
{
    scanf("%d", &z);

    for(int testcase = 0;testcase < z;testcase++)
    {

        scanf("%d %d", &m, &n);

        // M = (int***)malloc((m+1)*sizeof(int**));

        M = (int***)malloc(4*sizeof(int**));

        for(int dziet = 0; dziet < 4; dziet++)
            *(M+dziet) = (int**)malloc((m+1)*sizeof(int*));

        for(int dziet = 0; dziet < 4; dziet++)
            for(int w=0;w < m+1;w++)
                *(*(M+dziet)+w) = (int*)calloc(n+1, sizeof(int));

        for(int w=1;w < m+1;w++)
            for(int k=1;k < n+1;k++)
            {
                int pom;

                scanf("%d", &pom);
                *dostep(w, k, pom) = 1;
                // scanf("%d", &dzietn);
                // *dostep(w, k) = 1;
            }

        genSpref();

        scanf("%d", &k);

        while (k--)
        {
            int x1,y1;
            int x2,y2;

            scanf("%d %d", &x1, &y1);
            scanf("%d %d", &x2, &y2);

            wypiszOdp(x1, y1, x2, y2);
        }

        zwolnijpamiec();
    }


    return 0;
}