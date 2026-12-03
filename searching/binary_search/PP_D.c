#include<stdio.h>
#include<math.h>

// using namespace std;

int z;
double x,y,c;

// inline

double wysX(double przeciw, double a)
{
    return sqrt(przeciw*przeciw - a*a); 
}

double bins()
{
    double l = 0, r;
    double a;

    if(x > y)
        r = y;
    else r = x;
    
    while(r-l > (1e-3))
    {
        a = (r+l)/2;

        if(1/wysX(x,a) + 1/wysX(y,a) >= 1/c)
            r = a;
        else l = a;
    }

    return (r+l)/2;
}

int main()
{
    scanf("%i",&z);

    for(int i=0;i < z;i++)
    {
        scanf("%lf %lf %lf", &x, &y, &c);


        printf("%.3lf \n", bins());
    }

    // printf("OK");

    return 0;
}