#include<stdio.h>
#include<math.h>

int z;
int n;
int d;
int kordyxy[2];
int k;

int wspkier[(int)1e6+1];

inline int kwadrat(int a)
{
    return a*a;
}

// Odleglosc
double odl(int ktory)
{
    double zmienna = (double) ((double) wspkier[ktory]*kordyxy[0]-kordyxy[1])/((double) sqrt((double) wspkier[ktory]*wspkier[ktory] +1));
    return (double) ((double) wspkier[ktory]*kordyxy[0]-kordyxy[1])/((double) sqrt((double) wspkier[ktory]*wspkier[ktory] +1));
    //ujemna jak prosta jest "ponizej" punktu a dodatnia wpp
}

// Pierwszy z prawej mniejszy
int binsR(int l, int r, int odczg)
{
    l--;
    int s;
    // jak dodatnia to ograniczamy z prawej czyli "od gory"
    while(l != r)
    {
        s = (l+r+1)/2;

        double u = odl(s);
        if(odl(s) >= (double) odczg)
        // if((long) wspkier[s]*kordyxy[0]-kordyxy[1] > (long) odczg*odczg*(wspkier[s]*wspkier[s] +1))
            r = s-1;
        else l = s;
    }

    return l;
}

// Pierwszy z lewej większy
int binsL(int l, int r, int odczg)
{
    r++;
    int s;
    // jak dodatnia to ograniczamy z prawej czyli "od gory"
    while(l != r)
    {
        s = (l+r)/2;

        double u = odl(s);
        if(odl(s) <= (double) odczg)
        // if((long) wspkier[s]*kordyxy[0]-kordyxy[1] < (long) odczg*odczg*(wspkier[s]*wspkier[s] +1))
            l = s+1;
        else r = s;
    };

    return l;
}


int main()
{
    scanf("%i", &z);

    for(int prztest=0;prztest < z;prztest++)
    {
        scanf("%i", &n);
        for(int i=0;i < n;i++)
           scanf("%i", &wspkier[i]);

        scanf("%i", &d);
        for(int i = 0;i < d;i++)
        {
            scanf("%i %i %i", &kordyxy[0], &kordyxy[1], &k);

            int pom = binsR(0,n-1, 0);
            
            if(pom == -1)
                pom++;
            // else if((double) fabs(odl(wspkier[pom])) > (double) fabs(odl(wspkier[pom+1])))
            else if((long long) kwadrat(wspkier[pom]*kordyxy[0]-kordyxy[1])*(kwadrat(wspkier[pom+1])+1) > (long long) kwadrat(wspkier[pom+1]*kordyxy[0]-kordyxy[1])*(kwadrat(wspkier[pom])+1))
                pom++;

            printf("%i ", pom);

            int rightb = binsL(0,n-1, k);
            rightb--;

            int leftb = binsR(0,n-1, -k);
            leftb++;

            printf("%i\n", rightb-leftb+1);
        }
    }

    return 0;
}
