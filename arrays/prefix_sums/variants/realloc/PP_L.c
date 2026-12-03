#include<stdio.h>
#include<stdlib.h>
#define val 7

// m to liczba wierszy a n liczba kolumn a k liczba pytan
int z, m, n, k;
int lastM = -1, lastN = -1;
int ***M;

int * dostep(int wiersz, int kolumna, int dzietn)
{
    return (*(*(M+wiersz)+kolumna)+dzietn);
}


void genSpref()
{
    for(int w = 1;w < m+1;w++)
        for(int k = 1;k < n+1;k++)
            for(int dzietn = 0; dzietn < 4;dzietn++)
                *dostep(w,k,dzietn) += *dostep(w-1,k,dzietn) + *dostep(w,k-1,dzietn) - *dostep(w-1,k-1,dzietn);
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
    {
        iledzietn = *dostep(x2, y2, dzietn) + *dostep(x1-1, y1-1, dzietn);
        iledzietn -= *dostep(x2, y1-1, dzietn) + *dostep(x1-1, y2, dzietn);

        if(iledzietn > 0 && min == -1)
            min = dzietn;

        if(iledzietn > 0)
            max = dzietn;
    }

    printf("%d %d\n", min, max);
}

void zwolnijpamiec(int wie, int kol, int startw)
{
    for(int w = startw;w < wie+1;w++)
    {
        for(int k = 0;k < kol+1;k++)
            free(*(*(M+w)+k));

        free(*(M+w));
    }

    if(startw == 0)
        free(M);
}

int main()
{
    scanf("%d", &z);

    for(int testcase = 0;testcase < z;testcase++)
    {
        scanf("%d %d", &m, &n);

        // if(m < lastM)
        //     zwolnijpamiec(lastM, lastN, m+1);

        M = (int***)realloc(M, (m+1)*sizeof(int**));

        for(int w=0;w < m+1;w++)
        {
            if(w > lastM)
                *(M+w) = (int**)malloc((n+1)*sizeof(int*));
            else
            if(n > lastN)
                *(M+w) = (int**)realloc(*(M+w), (n+1)*sizeof(int*));
        }

        for(int w=0;w < m+1;w++)
            for(int k=0;k < n+1;k++)
            {
                if(k > lastN || w > lastM)
                    *(*(M+w)+k) = (int*)malloc(4*sizeof(int));

                for(int i = 0;i < 4;i++)
                    *dostep(w, k, i) = 0;
            }

// Wczyt
        for(int w=1;w < m+1;w++)
            for(int k=1;k < n+1;k++)
            {
                int pom;

                scanf("%d", &pom);
                *dostep(w, k, pom) = 1;
            }
// 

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

        lastM = m;
        lastN = n;
    }

    zwolnijpamiec(lastM, lastN, 0);

    return 0;
}