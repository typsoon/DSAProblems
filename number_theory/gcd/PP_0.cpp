#include <stdio.h>

// using namespace std;

int z;
int a,b;

void swap(int* a, int * b)
{
    int c = *a;
    *a = *b;
    *b = c;
}

//void swap(int &a, int &b)
//{
//    int c = a;
//    a = b;
//    b = c;
//}


int NWD(int a, int b)
{
//    swap(&a,&b);
//    swap(a,b);

    if(!a)
        return b;

    return NWD(b%a, a);
}

int main()
{
    scanf("%i", &z);

    for(int i=0;i < z;i++)
    {
        scanf("%i %i", &a,&b);

        printf("%i\n", NWD(a,b));
    }

    return 0;
}
