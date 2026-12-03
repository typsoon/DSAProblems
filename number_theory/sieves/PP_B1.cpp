#include<stdio.h>
#include<math.h>

int z;
int a,b;
//const int rozmiar = 1e7+1;
const int rozmiar = 10000001;
//int minpierwszy[rozmiar];
//int spref[rozmiar];
int minpierwszy[10000001] = {0};
int spref[10000001] = {0};


void sito()
{
    minpierwszy[0] = minpierwszy[1] = 1;

    for(int i=2;i < rozmiar;i++)
    {
        spref[i] = spref[i-1];
        if(!minpierwszy[i])
        {
            spref[i]++;

            for(int l=i;l<rozmiar;l+=i)
                if(!minpierwszy[l])
                    minpierwszy[l] = i;
        }
    }
}

int main()
{
//    ios_base::sync_with_stdio(false);

    sito();

    scanf("%i", &z);

    for(int i=0;i<z;i++)
    {
        scanf("%i %i", &a, &b);

        printf("%i %i %i\n",spref[b]-spref[a-1], minpierwszy[a], minpierwszy[b]);
    }

    return 0;
}
