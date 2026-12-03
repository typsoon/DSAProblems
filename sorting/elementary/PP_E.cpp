#include<stdio.h>

int z;
int n;
int patyki[(int)1e4+1];
long long iletroj;

void swap(int * a, int * b)
{
    int c = *a;
    *a = *b;
    *b = c;
}

// void bubblesort(int ileel)
// {
//     int ost = ileel-1;

//     for(int r = ost; r;r--)
//         for(int l=0;l < r;l++)
//         {
//             if(patyki[l+1] < patyki[l])
//             {
//                 swap(&patyki[l], &patyki[l+1]); 
//                 ost = l;
//             }
//             r = ost;
//         }
// }

void bubblesort(int ileel)
{
    for(int r = ileel-1; r;r--)
        for(int l=0;l < r;l++)
            if(patyki[l+1] < patyki[l])
                swap(&patyki[l], &patyki[l+1]);
}


void selectionsort(int ileel)
{
    int minpoz;

    for(int i=0;i < ileel;i++)
    {
        minpoz = i;
        for(int l=i+1;l < ileel;l++)
            if(patyki[l] < patyki[minpoz])
                minpoz = l;

        swap(&patyki[minpoz], &patyki[i]);
    }
}

void insertsort(int ileel)
{
    for(int l=0;l < ileel;l++)
    {
        int i = l, val = patyki[l];

        for(;i && patyki[i-1] > val;i--)
            patyki[i] = patyki[i-1];

        patyki[i] = val;
    }
}


int main()
{
    // long long a = (long long)1e14;

    // printf("%lld \n", a);

    scanf("%i", &z);

    for(int i=0;i < z;i++)
    {
        iletroj = 0;
        scanf("%i", &n);
        for(int l=0;l < n;l++)
            scanf("%i", &patyki[l]);

        // Sortowanie babelkowe
        // bubblesort(n);

        // Sortowanie przez wybieranie
        // selectionsort(n);

        // Sortowanie przez wstawianie
        insertsort(n);

        for(int i=0;i < n; i++)
            printf("%i ", patyki[i]);

        for(int l=0;l < n-1;l++)
        {
            int trzeci = l+1, r;

            for(r = l+1;r < n-1;r++)
            {
                for(;trzeci != n-1 && patyki[trzeci+1] < patyki[l] + patyki[r]; trzeci++);
                iletroj += (long long) trzeci-r;
            }
        }
        printf("\n%lld\n", iletroj);
    }

    // printf("\n");

    return 0;
}