#include<stdio.h>
#include<string.h>
#include<ctype.h>

int ilewyrazow;
int iledobrych;

int ABS(int num)
{
    if(num < 0)
        num *= -1;
    
    return num;
}

typedef struct
{
    char wyraz[50];
    int dl;
    int nrlinii; 
}ciag;

ciag dobre[(int)1e3+1];


int isgood(char * napis, char * SlSpec)
{
    int dlSpec = strlen(SlSpec);
    int dl = strlen(napis);

    if(ABS(dl - dlSpec) >= 2)
        return 0;

    int czybylblad = 0;
    int shift = 0;

    for(int i = 0; i < dlSpec;i++)
        if(tolower(napis[shift + i]) != tolower(SlSpec[i]))
        {  
            if(czybylblad)
                return 0;
            
            czybylblad++;
            shift = dl - dlSpec;
            if(shift > 0)
                i--;
        }

    return 1;
}   

void process(FILE *input, char * SlSpec)
{
// W to slowo, N to nie slowo, E to enter
    int nrlinii = 1;
    char tryb = 'N';
    char aktznak;
    // char poprzznak;
    
    ciag aktciag;

    while (!feof(input))
    {
        aktznak = getc(input);
        // fscanf(input, "%c", &aktznak);

        while(aktznak == '/')
        {
            char pom = getc(input);

            if(pom == '*')
            {
                int glebokosc = 0;
                char poprz = '/';

                while(1)               
                {
                    if(poprz == '/' && pom == '*')
                    {
                        glebokosc++;  
                        pom = getc(input);
                    }
                    else if(poprz == '*' && pom == '/')
                    {
                        glebokosc--;
                        if(glebokosc == 0)
                            break;

                        pom = getc(input);
                    }

                    poprz = pom;
                    pom = getc(input);
                }

                aktznak = getc(input);
            }
            else
            {
                ungetc(pom, input);
                break;
            }
        }

        switch (tryb)
        {
        case 'N':
            
            if(isalpha(aktznak))
            {
                aktciag.wyraz[0] = tolower(aktznak);
                aktciag.dl = 1;

                aktciag.wyraz[aktciag.dl] = 0;

                tryb = 'W';
            }
            break;
        
        case 'W':

            if(isalnum(aktznak))
            {
                aktciag.wyraz[aktciag.dl] = tolower(aktznak);
                aktciag.dl++;

                aktciag.wyraz[aktciag.dl] = 0;
            }
            else
            {
                ilewyrazow++;

                if(isgood(aktciag.wyraz, SlSpec))
                {
                    aktciag.nrlinii = nrlinii;
                    dobre[iledobrych] = aktciag;
                    iledobrych++;
                }
                    
                tryb = 'N';
            }

            break;
        }   

        if(aktznak == '\n')
            nrlinii++;
    }
}


void wypis(FILE *output)
{
    for(int i = 0; i < iledobrych; i++)
        fprintf(output, "Linia %d: %s\n", dobre[i].nrlinii, dobre[i].wyraz);

    fprintf(output, "Wyrazy: %d\n", ilewyrazow);
    fprintf(output, "Wyrazy specjalne: %d", iledobrych);
}

// int main()
int main(int n, char*tab[])
{
    // int n = 4;
    // char * tab[] = {"da", "0.in", "0.out", "KROPKA"}; 

    if(n < 4)
        return 0;

    FILE *input = fopen(tab[1], "r");
    if(input == NULL)
        return 0;

    FILE *output = fopen(tab[2], "w");
    if(output == NULL)
        return 0;

    process(input, tab[3]);
    
    wypis(output);

    fclose(input);
    fclose(output);

    return 0;
}