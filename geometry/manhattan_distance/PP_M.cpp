#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<string.h>
#define maxn (int)5e5+1

int z;
int n;

int OdpL, OdpP;

typedef struct
{
    int x;
    int y;
    char imie[15];
} domek;


int comp(const void * a, const void * b)
{
    domek * X = ((domek *)a);
    domek * Y = ((domek *)b);

    return X->x - Y->x;
}

// inda < indb
int Odl(int inda, int indb, domek DOMY[])
{
    return abs(DOMY[indb].x - DOMY[inda].x) + (abs(DOMY[indb].y) + abs(DOMY[inda].y));
}

int min(int a, int b)
{
    if(a > b)
        return b;

    return a;
}

void CraftOdp(domek DOMY[])
{
    int L = 1, AktL = 0;

    OdpL = L = 0;
    OdpP = 1;

    for(int P=2;P < n;P++)
    {
        for(;L < P;L++)
        {
            if(Odl(AktL, P, DOMY) > Odl(L, P, DOMY))
                AktL = L;
            else if(Odl(OdpL, OdpP, DOMY) > Odl(AktL, P, DOMY))
            {
                OdpL = AktL;
                OdpP = P;
            }
        }

        if(Odl(OdpL, OdpP, DOMY) > Odl(AktL, P, DOMY))
        {
            OdpL = AktL;
            OdpP = P;
        }
    }
}


int main()
{
    scanf("%d", &z);

    while (z--)
    {
        scanf("%d", &n);

        domek DOMY[n];

        for(int i = 0; i < n; i++)
        {
            memset(DOMY[i].imie, '\0', 15);

            scanf("%d %d %s", &DOMY[i].x, &DOMY[i].y, DOMY[i].imie);
        }

        qsort(DOMY, n, sizeof(domek), comp);

        CraftOdp(DOMY);

        printf("%d \n%s %s\n", Odl(OdpL, OdpP, DOMY), DOMY[OdpL].imie, DOMY[OdpP].imie);
    }

    return 0;
}