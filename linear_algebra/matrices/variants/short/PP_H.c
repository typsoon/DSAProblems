#include<stdio.h>
#include<math.h>
#define maxrozmmac 1500
#define MOD 1000

int z;
int AW, BW;
int AK, BK;
int p;

char operacja[20];

short macA[maxrozmmac][maxrozmmac];
short macB[maxrozmmac][maxrozmmac];
short wynik[maxrozmmac][maxrozmmac];
short tempWyn[maxrozmmac][maxrozmmac];

short mnozMOD(short a, short b)
{
    int odp = (a*b) % MOD;

    return odp;
}

void wyczysc(short mac[][maxrozmmac], int W, int K)
{
    for(int wie = 0; wie < W; wie++)
    for(int kol = 0; kol < K; kol++)
        mac[wie][kol] = 0;
}

// Wpisz wartosci X do Y
void przepisz(short X[][maxrozmmac], short Y[][maxrozmmac], int W, int K)
{
    for(int wie = 0; wie < W; wie++)
    for(int kol = 0; kol < K; kol++)
        Y[wie][kol] = X[wie][kol];
}

void wczytaj(short mac[][maxrozmmac], int W, int K)
{
    for(int wie = 0; wie < W; wie++)
    for(int kol = 0; kol < K; kol++)
        scanf("%hd", &mac[wie][kol]);
}

void wypisz(short mac[][maxrozmmac], int W, int K)
{
    for(int wie = 0;wie < W;wie++)
    {   
        for(int kol = 0;kol < K;kol++)
        {
            if(mac[wie][kol] < 100)
            {
                printf("0");
                if(mac[wie][kol] < 10)
                    printf("0");
            }
            
            printf("%hd ", mac[wie][kol]);
        }

        printf("\n");
    }
}

// Mnozenie macierzy, XK = YW, wynik mnozenia jest macierza XW x YK
void MULTIPLY(short X[][maxrozmmac], short Y[][maxrozmmac], short wyn[][maxrozmmac], int XW, int XK, int YW, int YK)
{    
    wyczysc(tempWyn, XW, YK);

    for(int wie = 0; wie < XW; wie++)
        for(int poz = 0; poz < YW; poz++)
            for(int kol = 0; kol < YK; kol++)
                tempWyn[wie][kol] = (tempWyn[wie][kol] + mnozMOD(X[wie][poz], Y[poz][kol])) % MOD;

    przepisz(tempWyn, wyn, XW, YK);
}


void POWER(int WYM)
{
    wyczysc(wynik, WYM, WYM);
    for(int l=0;l < WYM;l++)
        wynik[l][l] = 1;

    przepisz(macA, macB, WYM, WYM);

    while(p)
    {
        if((p % 2) != 0)
            MULTIPLY(wynik, macB, wynik, WYM, WYM, WYM, WYM);

        MULTIPLY(macB, macB, macB, WYM, WYM, WYM, WYM);
        p /= 2;
    }
}

int main()
{  
    scanf("%i", &z);

    for(int i=0; i < z;i++)
    {
        scanf("%s", operacja);

        switch (operacja[0])
        {
        case 'P':
            scanf("%d", &p);
            scanf("%d%d", &AW, &AK);
            wczytaj(macA, AW, AK);

            if(AW != AK)
                printf("ERROR POWER\n");
            else
            {
                POWER(AW);
                wypisz(wynik, AW, AK);
            }

            break;
        
        case 'M':
            scanf("%d%d", &AW, &AK);
            wczytaj(macA, AW, AK);
            
            scanf("%d%d", &BW, &BK);
            wczytaj(macB, BW, BK);

            if(AK != BW)
                printf("ERROR MULTIPLY\n");
            else
            {
                MULTIPLY(macA, macB, wynik, AW, AK, BW, BK);
                wypisz(wynik, AW, BK);
            }
                
            break;
        }
    }

    return 0;
}