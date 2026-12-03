#include<stdio.h>
#include<stdlib.h>

int z;
int m,n;

int pozodp;
int RozmWPrOdp, RozmWLewOdp;

int * cukierki;
int * maxWLewo;
// int * maxWPrawo;
int * LastEnc;

void wypelnij(int * tab, int size, int val)
{
    for(int i = 0; i < size;i++)
        *(tab + i) = val;
}

void odLewej(int * maxWLewo)
{
    wypelnij(LastEnc, m, -1);   //-1 to liczba na pewno mniejsza od wszystkich w LastEnc

    *(maxWLewo + 0) = 1;
    *(LastEnc + *(cukierki+0) ) = 0;
    
    int L = 0, P = 1;

    for(;P < n; P++)
    {
        if(*(LastEnc + *(cukierki + P) ) >= L)
        {
            L = *(LastEnc + *(cukierki + P)) + 1;
            
            *(maxWLewo + P ) = P - L + 1;
        }
        else *(maxWLewo + P ) = *(maxWLewo + P -1) + 1;

        *(LastEnc + *(cukierki + P) ) = P;
    }
}

void odPrawejPlusOdp(int * maxWPrawo)
{
    wypelnij(LastEnc, m, n);    //n to liczba na pewno wieksza od wszystkich w LastEnc

    *(maxWPrawo + n-1) = 1;
    *(LastEnc + *(cukierki + n-1) ) = n-1;

    int L = n-2, P = n-1;
    pozodp = n-2;
    RozmWPrOdp = 1;
    RozmWLewOdp = *(maxWLewo+pozodp-1);

    for(;L >= 1; L--)
    {
        if(*(maxWLewo+L-1) + *(maxWPrawo+L+1) >= RozmWLewOdp + RozmWPrOdp)
        {
            RozmWPrOdp = *(maxWPrawo+L+1);
            RozmWLewOdp = *(maxWLewo+L-1);
            pozodp = L;
        }


        if(*(LastEnc + *(cukierki + L) ) <= P)
        {
            P = *(LastEnc + *(cukierki + L)) - 1;

            *(maxWPrawo + L ) = P - L + 1;
        }
        else *(maxWPrawo + L ) = *(maxWPrawo + L + 1) + 1;

        *(LastEnc + *(cukierki + L) ) = L;
    }
}

int main()
{   
    scanf("%d", &z);

    for(int testcase = 0; testcase < z;testcase++)
    {
        scanf("%d %d", &n, &m);
        // cukierki =  (int*)malloc(n * sizeof(int));
        cukierki =  (int*)realloc(cukierki, n*sizeof(int));
        for(int i=0;i < n;i++)
            scanf("%d", cukierki + i);

        // maxWPrawo =  (int*)calloc(n, sizeof(int));

        maxWLewo =  (int*)realloc(maxWLewo, n * sizeof(int));
        LastEnc =  (int*)realloc(LastEnc, m * sizeof(int));
        // maxWLewo =  (int*)malloc(n * sizeof(int));
        // LastEnc =  (int*)malloc(m * sizeof(int));


        odLewej(maxWLewo);
        odPrawejPlusOdp(maxWLewo);

        printf("%d %d %d\n", pozodp, RozmWLewOdp, RozmWPrOdp);

        // free(cukierki);
        // free(maxWLewo);
        // free(LastEnc);
    }

    free(cukierki);
    free(maxWLewo);
    free(LastEnc);

    return 0;
}