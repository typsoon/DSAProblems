#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<string.h>
#include<ctype.h>
#define maxn 20001
#define maxdlstr 1001

int z;
int n;
int ilegrup;

typedef struct
{
    int pozpoczgrupy;
    int dlgr;
}GRUPA;

GRUPA grupy[maxn];

// Przpisz grupę a do grupy b
void przepiszgrupe(GRUPA * a, GRUPA * b)
{
    b->dlgr = a->dlgr;
    b->pozpoczgrupy = a->pozpoczgrupy;
}

int custstrcmp(char * a, char * b)
{
    int poza = 0;
    for(;a[poza] != '\0';poza++)
    {
        if(tolower(a[poza]) != tolower(b[poza]))
            return tolower(a[poza]) - tolower(b[poza]);
    }

    return tolower(a[poza]) - tolower(b[poza]);
}


char ** kandydatki;

void przejscieShella1(int odstep)
{
    for(int nrfrag = 0;nrfrag < odstep;nrfrag++)
        for(int poz = odstep + nrfrag;poz < n;poz += odstep)
        {
            char * val = kandydatki[poz];

            int sch = poz;

            for(;sch >= odstep && custstrcmp(val, kandydatki[sch-odstep]) < 0;sch -= odstep)
                kandydatki[sch] = kandydatki[sch - odstep];

            kandydatki[sch] = val; 
        }
}

void Shellsort1(int elciag, int ostczyn)
{
    if(elciag > n)
        return;

    Shellsort1(elciag*3, 3);

    if(ostczyn <= 2)
        Shellsort1(elciag*2, 2);

    przejscieShella1(elciag);
}

void przejscieShella2(int odstep)
{
    for(int nrfrag = 0;nrfrag < odstep;nrfrag++)
        for (int poz = odstep + nrfrag; poz < ilegrup; poz += odstep)
        {
            GRUPA val;
            przepiszgrupe(&grupy[poz], &val);
            
            int sch = poz;

            for(;(sch >= odstep && val.dlgr > grupy[sch-odstep].dlgr) || (val.dlgr == grupy[sch-odstep].dlgr && val.pozpoczgrupy < grupy[sch-odstep].pozpoczgrupy);sch -= odstep)
                przepiszgrupe(&grupy[sch-odstep], &grupy[sch]);

            przepiszgrupe(&val, &grupy[sch]);
        }
}

void Shellsort2(int elciag, int ostczyn)
{
    if(elciag > ilegrup)
        return;

    Shellsort2(elciag*3, 3);

    if(ostczyn <= 2)
        Shellsort2(elciag*2, 2);

    przejscieShella2(elciag);
}

int main()
{  
    scanf("%i", &z);

    // kandydatki = (char**)calloc(maxn, sizeof(char*));
    // for(int l = 0;l < maxn;l++)
        // kandydatki[l] = (char*)calloc(maxdlstr, sizeof(char));

    kandydatki = (char**)malloc(maxn*sizeof(char*));
    for(int l = 0;l < maxn;l++)
        kandydatki[l] = (char*)malloc(maxdlstr * sizeof(char));


    for(int i = 0;i < z;i++)
    {
        scanf("%d", &n);

        for(int l=0;l < n;l++)
        {
            memset(kandydatki[l], 0, maxdlstr*sizeof(char));
            scanf("%s", kandydatki[l]);
        }

        Shellsort1(1, 1);

        grupy[0].pozpoczgrupy = 0;
        grupy[0].dlgr = 0;
        ilegrup = 1;

        for(int l = 1;l < n;l++)
        {
            grupy[ilegrup-1].dlgr++;

            if(custstrcmp(kandydatki[l-1], kandydatki[l]) != 0)
            {                
                grupy[ilegrup].pozpoczgrupy = l;
                grupy[ilegrup].dlgr = 0;
                ilegrup++;
            }
        }

        grupy[ilegrup-1].dlgr++;

        Shellsort2(1,1);

//      Wypis
        printf("%d\n", ilegrup);
        for(int l = 0;l < ilegrup;l++)
            printf("%s %d\n", kandydatki[grupy[l].pozpoczgrupy], grupy[l].dlgr);
// 
    }
    
    
    for(int l = 0;l < maxn;l++)
        free(kandydatki[l]);
    free(kandydatki);
    
    return 0;
}