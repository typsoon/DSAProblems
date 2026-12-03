#include<iostream>
#include<string.h>
#include<fstream>

using namespace std;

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

void process(ifstream &input, char * SlSpec)
{
// W to slowo, N to nie slowo, E to enter
    int nrlinii = 1;
    char tryb = 'N';
    char aktznak;
    // char poprzznak;
    
    ciag aktciag;

    while (!input.eof())
    {
        aktznak = input.get();
        // fscanf(input, "%c", &aktznak);

        while(aktznak == '/')
        {
            char pom = input.get();

            if(pom == '*')
            {
                int glebokosc = 0;
                char poprz = '/';

                while(1)               
                {
                    if(poprz == '/' && pom == '*')
                    {
                        glebokosc++;  
                        pom = input.get();
                    }
                    else if(poprz == '*' && pom == '/')
                    {
                        glebokosc--;
                        if(glebokosc == 0)
                            break;

                        pom = input.get();
                    }

                    poprz = pom;
                    pom = input.get();
                }

                aktznak = input.get();
            }
            else
            {
                input.unget();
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


void wypis(ofstream &output)
{
    for(int i = 0; i < iledobrych; i++)
        output << "Linia " << dobre[i].nrlinii << ": " << string(dobre[i].wyraz) << '\n';
        // fprintf(output, "Linia %d: %s\n", dobre[i].nrlinii, dobre[i].wyraz);

    output << "Wyrazy: " << ilewyrazow << '\n';
    output << "Wyrazy specjalne: " << iledobrych << '\n';
}

// int main()
int main(int n, char*tab[])
{
    // int n = 4;
    // char * tab[] = {"da", "0.in", "0.out", "KROPKA"}; 

    if(n < 4)
        return 0;

    ifstream input;
    input.open(string(tab[1]));// = fopen(tab[1], "r");
    if(input.bad())
        return 0;

    ofstream output;
    output.open(string(tab[2]));
    if(output.bad())
        return 0;

    process(input, tab[3]);
    
    wypis(output);

    input.close();
    output.close();

    return 0;
}