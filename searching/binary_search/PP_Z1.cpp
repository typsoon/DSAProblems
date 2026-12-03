#include<stdio.h>
#include<math.h>

const long long MaxOdp = 1e12;

int z;
int n,a,b;
int m,c,d;
int k;

    
int ilelinprzed(int wspk, int wyrwol, int max, long long arg)
{
    if(!wspk)
    {
        if(arg >= wyrwol)
            return max;
        return 0;
    }

    long long ile = (arg-wyrwol+wspk)/wspk;
    if(ile < 0)
        ile = 0;
    else if(ile > (long long) max)
        ile = (long long) max;
    
    return (int) ile;
}

int bins()
{
    long long l=0, r=MaxOdp, s;

    while(l != r)
    {
        s = (l+r)/2;

        // int pom = ilelinprzed(a,b,n, s) + ilelinprzed(c,d,m, s);
        if(ilelinprzed(a,b,n, s) + ilelinprzed(c,d,m, s) >= k)
            r = s;
        else l = s+1;
    }

    return (int) l;
}

int main()
{
    scanf("%d", &z);
 
    for(int i=0;i < z;i++)
    {
        scanf("%d %d %d", &n, &a, &b);
        scanf("%d %d %d", &m, &c, &d);
        scanf("%d", &k);

        printf("%d \n", bins());
    }


    return 0;
}