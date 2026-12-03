#include<stdio.h>
#include<math.h>

int z;
int a,b;
const int rozmiar = 1e7+1;//10000001;
int maxpierwszy[(int)1e7+1] = {0};
int spref[(int)1e7+1];

int czydoskonala(int l)
{
    long suma = 1;
    int czynnik, p;

    for(int pom = l;pom != 1 && suma <= (long) l;)
    {
        p = maxpierwszy[pom];
        czynnik = 1;

        while(!(pom%p))
        {
            czynnik = czynnik*p+1;
            pom /= p;
        }

        suma *= (long) czynnik;
    }

    if(suma == (long) 2*l && l != 1)
        return 1;

    return 0;
}

int czyincspref(int l, int i)
{
    if((long) i*i > (long) l && maxpierwszy[l/i] == l/i)
        return 1;

    if(!(l%i) && (long) i*i == (long)l/i)
        return 1;

    return 0;
}

void sitoispref()
{
//    maxpierwszy[0] = maxpierwszy[1] = 1;

    for(int i=2;i < rozmiar;i++)
    {
        if(!maxpierwszy[i])
        {
            maxpierwszy[i] = i;

            for(int l=2*i;l < rozmiar;l += i)
            {
                maxpierwszy[l] = i;

                if(czyincspref(l, i))
                    spref[l]++;
            }
        }
    }

    for(int i=2;i < rozmiar;i++)
        spref[i] += spref[i-1];
}

void wypis(int l)
{
    if(czydoskonala(l))
        printf(" TAK");
    else printf(" NIE");
}

int main()
{
    sitoispref();

    scanf("%i", &z);

    for(int i=0;i < z;i++)
    {
        scanf("%i %i", &a, &b);

        printf("%i",spref[b]-spref[a-1]);

        wypis(a);
        wypis(b);
        printf("\n");
    }

    return 0;
}
