#include<stdio.h>
#include<math.h>

int z;
int n;

char czypierwsza(int l)
{
    for(int i=2;i*i <= l;i++)
        if(!(l%i))
            return 0;

    return 1;
}

int main()
{
    scanf("%i", &z);

    for(int i=0;i<z;i++)
    {
        scanf("%i", &n);
        if(czypierwsza(n))
            printf("%i jest pierwsza\n",n);
        else
            printf("%i jest zlozona\n",n);
    }

    return 0;
}
