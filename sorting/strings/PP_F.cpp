#include<stdio.h>
#include<string.h>
#include<ctype.h>

int z;
int n;

typedef struct
{
    char oryg[102];
    char posort[102];
} wyraz;

wyraz * slowa[(int)1e4+1];
wyraz tab[(int)1e4+1];


typedef struct
{
    int poczatek;
    int dl;
}BLOK;

BLOK bloki[(int)1e4+1];


void uprosc(char * ciag)
{
    for(int i = 0;ciag[i] != '\0';i++)
    {
        ciag[i] = tolower(ciag[i]);
        char val = ciag[i];
        int r = i;
        
        for(;r && ciag[r-1] > val;r--)
            ciag[r] = ciag[r-1];
        
        ciag[r] = val;
    }
}

void selectionsort(int ileel)
{
    int pozmin;
    for(int i = 0; i < ileel; i++)
    {
        pozmin = i;

        for(int l=i+1;l < ileel;l++)
            if(strcmp(slowa[l]->posort, slowa[pozmin]->posort) < 0)
                pozmin = l;

        wyraz * pom = slowa[pozmin];
        slowa[pozmin] = slowa[i];
        slowa[i] = pom;
    }
}

void bsortpocz(int ileel)
{
    for(int r = ileel-1; r ; r--)
        for(int l = 1;l < r;l++)
            if(bloki[l].dl > bloki[l-1].dl)
            {
                BLOK pomblok = bloki[l];

                bloki[l] = bloki[l-1];
                bloki[l-1] = pomblok;
            }
}

void insertsortpocz(int ileel)
{
    BLOK val;
    for(int i=1;i < ileel;i++)
    {
        val = bloki[i];
        int r = i;

        for(;r && bloki[r-1].dl < val.dl;r--)
            bloki[r] = bloki[r-1];

        bloki[r] = val;
    }
}

int main()
{
    scanf("%i", &z);

    for(int i = 0;i < z;i++)
    {

//     odczyt i prepreprocess
        scanf("%i", &n);

        for(int l=0;l < n;l++)
            slowa[l] = tab+l;

        for(int l = 0 ;l < n;l++)
        {
            for(int i=0;i<102;i++)
            {
                slowa[l]->oryg[i] = 0;
                slowa[l]->posort[i] = 0;
            }
            
            scanf("%s", slowa[l]->oryg);
            strcpy(slowa[l]->posort, slowa[l]->oryg);
            uprosc(slowa[l]->posort);
        }

        selectionsort(n);

// 
        int ilegrup = 1;
        for(int l=1;l < n;l++)
        {
            if(strcmp(slowa[l]->posort, slowa[l-1]->posort) != 0)
            {
                bloki[ilegrup-1].dl = l - bloki[ilegrup-1].poczatek;
                bloki[ilegrup].poczatek = l;
                ilegrup++;
            }
        }
        bloki[ilegrup-1].dl = n - bloki[ilegrup-1].poczatek;
        
        // bsortpocz(ilegrup);
        insertsortpocz(ilegrup);

        printf("%d", ilegrup);
        for(int l=0;l < ilegrup;l++)
        {
            int wyp = bloki[l].poczatek;
            printf("\n%d ", bloki[l].dl);

            do
                printf("%s ", slowa[wyp]->oryg);
            while (++wyp < n && strcmp(slowa[wyp]->posort, slowa[wyp-1]->posort) == 0);                
        }
        printf("\n");
    }

    return 0;
}