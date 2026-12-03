#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int z, n;
int d, m;

void* zapytania;


void * W0(int n)
{
    int* tablica = (int*)malloc(n*sizeof(int));

    for(int i=0;i < n;i++)
        scanf("%d", &tablica[i]);

    scanf("%d", &m);

    zapytania = malloc(m*sizeof(int));
    int* Zapyt = (int*)zapytania;

    for(int i=0;i < m;i++)
        scanf("%d", &Zapyt[i]);

    return (void*)tablica;
}

int C0(void * x, void * y)
{
    int a = *((int*)x);
    int b = *((int*)y);

    if(a > b)
        return 1;

    if(a == b)
        return 0;

    return -1;
}

// Zwalnianie

// void (*W1)(int n) = W0;

int C1(void * x, void * y)
{
    int a = *((int*)x);
    int b = *((int*)y);

    if(abs(a) > abs(b) || (abs(a) == abs(b) && a > b))
        return 1;

    if(a == b)
        return 0;

    return -1;
}


typedef struct
{
    int pierwsza, druga;
}punkt;


void * W2(int n)
{
    punkt * tablica = (punkt*)malloc(n*sizeof(punkt));

    for(int i=0;i < n;i++)
    {
        // tablica[i] = (punkt)malloc(sizeof(punkt));
        scanf("%d %d", &tablica[i].pierwsza, &tablica[i].druga);
    }

    scanf("%d", &m);

    zapytania = malloc(m*sizeof(punkt));
    punkt* Zapyt = (punkt*)zapytania;

    for(int i=0;i < m;i++)
    {
        // Zapyt[i] = (punkt)malloc(sizeof(punkt));
        scanf("%d %d", &Zapyt[i].pierwsza, &Zapyt[i].druga);
    }

    return (void*)tablica;
}

int C2(void * x, void * y)
{
    punkt a = *((punkt*)x);
    punkt b = *((punkt*)y);

    if(a.pierwsza > b.pierwsza || (a.pierwsza == b.pierwsza && a.druga > b.druga))
        return 1;

    if(a.pierwsza == b.pierwsza && a.druga == b.druga)
        return 0;

    return -1;
}

// W3 = W2
// Z3 = Z2

int C3(void * x, void * y)
{
    punkt a = *((punkt*)x);
    punkt b = *((punkt*)y);

    if(a.druga > b.druga || (a.druga == b.druga && a.pierwsza > b.pierwsza))
        return 1;

    if(a.druga == b.druga && a.pierwsza == b.pierwsza)
        return 0;

    return -1;
}


typedef struct
{
    char name[16];
    int salary;
}osoba;


void * W4(int n)
{
    osoba * tablica = (osoba*)malloc(n*sizeof(osoba));

    for(int i=0;i < n;i++)
    {
        // tablica[i] = (punkt)malloc(sizeof(punkt));
        scanf("%s %d", tablica[i].name, &tablica[i].salary);
    }

    scanf("%d", &m);

    zapytania = malloc(m*sizeof(osoba));
    osoba* Zapyt = (osoba*)zapytania;

    for(int i=0;i < m;i++)
    {
        // Zapyt[i] = (osoba)malloc(sizeof(osoba));
        scanf("%s %d", Zapyt[i].name, &Zapyt[i].salary);
    }

    return (void*)tablica;
}

int C4(void * x, void * y)
{
    osoba a = *((osoba*)x);
    osoba b = *((osoba*)y);

    if(strcmp(a.name, b.name) > 0 || (strcmp(a.name, b.name) == 0 && a.salary > b.salary))
        return 1;

    if(strcmp(a.name, b.name) == 0 && a.salary == b.salary)
        return 0;

    return -1;
}

// W5 = W4
// Z5 = Z2

int C5(void * x, void * y)
{
    osoba a = *((osoba*)x);
    osoba b = *((osoba*)y);

    if(a.salary > b.salary || (a.salary == b.salary && strcmp(a.name, b.name) > 0))
        return 1;

    if(a.salary == b.salary && strcmp(a.name, b.name) == 0)
        return 0;

    return -1;
}


typedef struct
{
    void *(*wczyt)(int ileEl);
    int (*porownaj)(void * x, void * y);
    // void (*zwolnij)(void * tablica);
    int RozmiarEl;
}FunkcjeIStale;


FunkcjeIStale Zestawy[6] = {
{&W0, &C0, sizeof(int)},
{&W0, &C1, sizeof(int)},
{&W2, &C2, sizeof(punkt)},
{&W2, &C3, sizeof(punkt)},
{&W4, &C4, sizeof(osoba)},
{&W4, &C5, sizeof(osoba)}
};


int search(void *x, void *tab, int n, int size, int (*cmp)(void*, void*))
{
    int l = 0, r = n;
    int s;

    while (r - l)
    {
        s = (l+r)/2;

        if(cmp((tab + s*size), x) < 0)
            l = s+1;
        else r = s;
    }
    
    return r;
}

int main()
{
    scanf("%d", &z);


    while (z--)
    {
        scanf("%d %d", &n, &d);

        void * tablica = Zestawy[d].wczyt(n);

        for(int i = 0; i < m;i++)
        {
            int wynik = search(zapytania + i*Zestawy[d].RozmiarEl, tablica, n, Zestawy[d].RozmiarEl, Zestawy[d].porownaj);
            if(wynik == n)
                printf("BRAK\n");
            else printf("%d\n", wynik); 
        }

        free(tablica);
        free(zapytania);
    }   
   

    return 0;
}