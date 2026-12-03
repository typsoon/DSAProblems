#include<stdio.h>
#include<math.h>
#define maxn (int)((7e7)+10)
// #define maxn (int)(7e5+10)

int z;
int S = 10000;

char czyzlozona[maxn];
int pierwsze[maxn/2];
// int pierwsze[(int)1e7];

void sito(int n)
{
    int maxPierwInd = 0;
    char blokCzyZl[S];
    
    int pierwiastek = sqrt(n);
    for(int i = 2; i <= pierwiastek;i++)
    {
        if(czyzlozona[i] == 0)
        {
            pierwsze[maxPierwInd++] = i;

            for(int j = i*i;j <= pierwiastek;j += i)
                czyzlozona[j] = 1;
        }
    }

    for(int k = 0; k*S < n;k++)
    {
        // memset(blokCzyZl, 0, S*sizeof(char));
        for(int i=0;i < S;i++)
            blokCzyZl[i] = 0;

        for(int indP = 0;indP < maxPierwInd;indP++)
        {
            int start = (k*S)/pierwsze[indP] +1;
            
            start *= pierwsze[indP];
            if(start == pierwsze[indP])
                start += pierwsze[indP];

            for(int j = start;j < S;j += pierwsze[indP])
                blokCzyZl[j] = 1;
        }

        if(k == 0)
            blokCzyZl[0] = blokCzyZl[1] = 1;

        for(int i=0;i < S && k*S+i <= n;i++)
        {
            czyzlozona[k*S+i] = blokCzyZl[i];
            
            // if(blokCzyZl[i] == 0)
            //     pierwsze[maxPierwInd++] = k*S+i;
        }
    }
}


int main()
{
    sito(maxn-1);

    scanf("%d", &z);

    int a;
    while (z--)
    {
        scanf("%d", &a);

        if(czyzlozona[a] == 1 || a <= 1)
            printf("%d\n", 0);
        else printf("%d\n", 1);
    }

    return 0;
}