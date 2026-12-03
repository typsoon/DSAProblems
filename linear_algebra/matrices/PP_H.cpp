#include<stdio.h>
#include<math.h>
#define maxrozmmac 1500
#define MOD 1000

int z;
int n1, m1;
int n2, m2;
long long p;
char operacja[20];
int macA[maxrozmmac][maxrozmmac];
int macB[maxrozmmac][maxrozmmac];
int wynik[maxrozmmac][maxrozmmac];

short mnozMOD(short a, short b)
{
    short sgn = 1;

    if(a > 500)
    {
        sgn *= -1;
        a = 500-a;
    }

    if(b > 500)
    {
        sgn *= -1;
        b = 500 - b;
    }

    return (sgn*(a*b))%MOD;
}

// Wpisz wartosci X do Y
void przepisz(int X[][maxrozmmac], int Y[][maxrozmmac], int W, int K)
{
    for(int wie = 0;wie < W;wie++)
    for(int kol = 0;kol < K;kol++)
        Y[wie][kol] = X[wie][kol];
}

void wczytaj(int mac[][maxrozmmac], int W, int K)
{
    for(int wie = 0;wie < W;wie++)
    for(int kol = 0;kol < K;kol++)
        scanf("%d", &mac[wie][kol]);
}

void wypisz(int mac[][maxrozmmac], int W, int K)
{
    int l;

    for(int wie = 0;wie < W;wie++)
    {   
        for(int kol = 0;kol < K;kol++)
        {
            l = mac[wie][kol] % MOD;

            for(int pot10 = 100;pot10;pot10 /= 10)
                if(l < pot10)
                    printf("0");
                else break;
            
            printf("%d ", l);
        }

        printf("\n");
    }
}


void wyczysc(int mac[][maxrozmmac])
{
    for(int wie = 0;wie < maxrozmmac;wie++)
    for(int kol = 0;kol < maxrozmmac; kol++)
        mac[wie][kol] = 0;
}

// Mnozenie macierzy, XK = YW, wynik mnozenia jest macierza XW x YK
void MULTIPLY(int X[][maxrozmmac], int Y[][maxrozmmac], int wyn[][maxrozmmac], int XW, int XK, int YW, int YK)
{
    int tempWyn [XW][maxrozmmac];
    
    for(int wie=0;wie < XW;wie++)
        for(int kol =0;kol < YK;kol++)
            tempWyn[wie][kol] = 0;

    for(int wie = 0;wie < XW;wie++)
        for(int poz = 0;poz < YK;poz++)
            for(int kol = 0;kol < XK;kol++)
                tempWyn[wie][kol] = (tempWyn[wie][kol] + X[wie][poz]*Y[poz][kol]) % MOD;

    przepisz(tempWyn, wyn, XW, YK);
}


void POWER(int WYM)
{
    int potega[WYM][maxrozmmac];

    for(int l=0;l < WYM;l++)
        wynik[l][l] = 1;

    przepisz(macA, potega, WYM, WYM);

    while(p)
    {
        if(p % 2)
            MULTIPLY(wynik, potega, wynik, WYM, WYM, WYM, WYM);

        MULTIPLY(potega, potega, potega, WYM, WYM, WYM, WYM);
        p /= 2;
    }
}

int main()
{  
    scanf("%i", &z);


    for(int i=0; i < z;i++)
    {
        wyczysc(macA);
        wyczysc(macB);
        wyczysc(wynik);

        scanf("%s", operacja);

        switch (operacja[0])
        {
        case 'P':
            scanf("%lld", &p);
            scanf("%d%d", &n1, &m1);
            wczytaj(macA, n1, m1);

            if(n1 != m1)
                printf("ERROR POWER\n");
            else
            {
                POWER(n1);
                wypisz(wynik, n1, m1);
            }

            break;
        
        case 'M':
            scanf("%d%d", &n1, &m1);
            wczytaj(macA, n1, m1);
            
            scanf("%d%d", &n2, &m2);
            wczytaj(macB, n2, m2);

            if(n2 != m1)
                printf("ERROR MULTIPLY\n");
            else
            {
                MULTIPLY(macA, macB, wynik, n1, m1, n2, m2);
                wypisz(wynik, n1, m2);
            }
                
            break;
        }
    }

    return 0;
}