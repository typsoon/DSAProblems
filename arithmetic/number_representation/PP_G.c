#include<stdio.h>
#include<string.h>
#include<math.h>
#include<ctype.h>
#define dlliczby 70

int z;
int p,q;
int r;
char liczba[dlliczby];
long long L;

int chtonum(char ch)
{  
    if(ch >= 65)
        return ch-55;
    return ch - 48;
}

char numtoch(int num)
{
    if(num>9)
        return num + 55;
    
    return num + 48;
}

void upsorscliczbe()
{

}
//liczbe z systemu p na system q
void CONVERT()     
{
    char wynikrev[dlliczby] = {};
    int r = strlen(liczba);
    long long na10 = 0;

    if(liczba[0] == '0')
    {
        printf("0\n");
        return;
    }

    for(int l = 0;l < r;l++)
    { 
        na10 *= (long long) p;
        na10 += (long long) chtonum(liczba[l]);
    }


    int poz = 0;
    while(na10)
    {
        wynikrev[poz] = numtoch((int) (na10% (long long) q));
        poz++;
        na10 /= (long long) q;
    }

//      Pierwszy wariant wypisu
    // while(poz)
    //     printf("%c", wynikrev[--poz]);
    // printf("\n");

//      Drugi wariant wypisu
    char odp[dlliczby] = {};
    int pozodp = 0;
    while(poz)
        odp[pozodp++] = wynikrev[--poz];

    printf("%s\n", odp);
}

//przeksztalc z dziesietnego na liczbe w uzp_2 w rejestrze o dl r
void WRITE()       
{
    // long long L;
    sscanf(liczba, "%lld", &L);
    char wynikrev[dlliczby] = {};

    if(L < 0)   
    {
        // L += (long long) (1 << (long long)(r-1));
        L += powl(2, r-1);
        wynikrev[r-1] = '1';
    }else wynikrev[r-1] = '0';
    
    // if(L < 0 || L >= (long long) (1 << (long long)(r-1)))
    if(L < 0 || L >= powl(2, r-1))
    {
        printf("ERROR\n");
        return;
    }

    // int potega = 1;
    int t = 0;
    while(L)
    {
        wynikrev[t] = numtoch((int)(L % 2));
        L /= 2;
        t++;
    }

    for(;t < r-1;t++)
        wynikrev[t] = '0';

    // for(;t >= 0; --t)
    //     printf("%c", wynikrev[t]);
    // printf("\n");


    char odp[dlliczby] = {};
    int pozodp = 0;
    while(t >= 0)
        odp[pozodp++] = wynikrev[t--];

    printf("%s\n", odp);
}

//wartosc dziesietna liczby zapisanej w uzp_2
void READ()         
{
    long long wynik = 0;

    if(liczba[0] == '1')
        wynik += -1;

    for(int l = 1;liczba[l];l++)
    {
        wynik *= (long long)2;
        wynik += (long long)chtonum(liczba[l]);
    }

    printf("%lld\n", wynik);
}

int main()
{
    scanf("%d", &z);

    for(int i = 0;i < z;i++)
    {
        for(int l=0;l < dlliczby;l++)
            liczba[l] = '\0';

        char polecenie[10];


        scanf("%s", polecenie);
        switch (polecenie[0])
        {
        case 'C':

            scanf("%d %d", &p, &q);
            scanf("%s", liczba);

            CONVERT();
            break;
        
        case 'W':

            scanf("%d", &r);
            scanf("%s", liczba);
            // scanf("%lld", &L);
            WRITE();
            break;

        case 'R':

            scanf("%s", liczba);
            READ();
            break;
        }

        // printf("\s", liczba);

    }


    return 0;
}