#include<iostream>
#include<vector>
#include<math.h>

using namespace std;

constexpr int IlePlanszy = 2e4;

// Gracz gra O a komputer X, zaczyna gracz
class plansza
{
public:

// liczba reprezentujaca plansze
    int hash;
// czy pozycja jest wygrywajaca, wiem, ze przypomina to pewna funkcja
    int czywygr;
// hash planszy powstalej przez wykonanie najlepszego ruchu
    int najlruch;
// Liczba zajetych pol 
    int ileZaj;

// plansza(int Jakihash);
    void Wypisz();
    int Ruch(int wiersz, int kolumna);
    bool CzyWygrana(char znak);
    vector<int> MozliweRuchy();
private:
    char CoNaPolu(int wiersz, int kolumna);
};

char plansza::CoNaPolu(int wiersz, int kolumna)
{   
    wiersz--;kolumna--;

    int jakaPotega = 3*wiersz+kolumna;
    int pomhash = hash;

    while (jakaPotega--)
        pomhash /= 3;

    switch (pomhash % 3)
    {
    case 0:
        return ' ';

    case 1:
        return 'O';
     
    // case 2:
    default:
        return 'X';
    }
}

void plansza::Wypisz()
{
    for(int w = 1; w < 4;w++)
    {
        for(int k = 1; k < 4;k++)
        {
            cout << " " << CoNaPolu(w, k);
            
            if(k != 3)
                cout << " |";
        }

        if(w != 3)
        {
            cout << '\n' << "---+---+---" << "\n";
        }
    }

    cout << "\n\n";
}

// Zwraca hash planszy po wykonaniu ruchu
int plansza::Ruch(int wiersz, int kolumna)
{
    if(wiersz < 1 || kolumna < 1 || wiersz > 3 || kolumna > 3)
        return -1;

    if(CoNaPolu(wiersz, kolumna) != ' ')
        return -1;

    int num = (ileZaj%2)+1;

    int podstawa = 1;
    for(int i =0; i < (wiersz-1)*3+kolumna-1;i++)
        podstawa *= 3;

    return hash + podstawa*num;
}

// dlaKogo = 2 oznacza X a dlaKogo = 1 oznacza O
bool plansza::CzyWygrana(char znak)
{
    int liczba;
    if(znak == 'X')
        liczba = 2;
    else liczba = 1;

//  Poziome
    int pomhash = hash;
    while (pomhash)
    {
        if(pomhash % 27 == (1+3+9)*liczba)
            return 1;
        pomhash /= 27;
    }
// 

//  Pionowe
    for(int k = 1; k < 4;k++)
    {
        char WPierwszW = CoNaPolu(1, k); 

        if(WPierwszW == znak && CoNaPolu(2, k) == WPierwszW && CoNaPolu(3, k) == WPierwszW)
            return 1;        
    }
// 

// Na ukos
    char pole22 = CoNaPolu(2,2);
    if(pole22 == znak && 
    (   (CoNaPolu(1,1) == pole22 && CoNaPolu(3,3) == pole22) || 
        (CoNaPolu(1,3) == pole22 && CoNaPolu(3,1) == pole22)    ))
        return 1;
// 

    return 0;
}

vector<int> plansza::MozliweRuchy()
{
    vector<int> ruchy;
    // Liczba reprezentujaca znak tego co sie rusza
    int aktLiczba;

    if(ileZaj % 2)
        aktLiczba = 2;
    else aktLiczba = 1;

    int podstawa = 1;
    for(int w = 1; w < 4;w++)
        for(int k = 1; k < 4;k++)
        {
            if(CoNaPolu(w, k) == ' ')
                ruchy.push_back(hash + aktLiczba*podstawa);

            podstawa *= 3;
        }

    return ruchy;
}


plansza PLANSZE[IlePlanszy];

int NadajWartosci(int akt)
{
    if(PLANSZE[akt].czywygr != 8)
        return PLANSZE[akt].czywygr;

    if(PLANSZE[akt].CzyWygrana('X'))
    {
        PLANSZE[akt].czywygr = 1;
        return 1;
    }

    if(PLANSZE[akt].CzyWygrana('O'))
    {
        PLANSZE[akt].czywygr = -1;
        return -1;
    }

    vector<int> ruchy = PLANSZE[akt].MozliweRuchy();
    if(ruchy.empty())
    {
        PLANSZE[akt].czywygr = 0;
        return 0;
    }

// Jak gra komputer to to jest 1
    int ktogra;
    if(PLANSZE[akt].ileZaj % 2)
        ktogra = 1;
    else ktogra = -1;

    PLANSZE[akt].czywygr = -2;
    for(auto nextpoz : ruchy)
    {
        PLANSZE[nextpoz].ileZaj = PLANSZE[akt].ileZaj+1;

        int rezultat = NadajWartosci(nextpoz) * ktogra;
        if(rezultat > PLANSZE[akt].czywygr)
        {
            PLANSZE[akt].czywygr = rezultat;
            PLANSZE[akt].najlruch = nextpoz;
        }
    }
    PLANSZE[akt].czywygr *= ktogra;


    return PLANSZE[akt].czywygr;
}

int main()
{
    for(int i=0;i < IlePlanszy;i++)
    {
        PLANSZE[i].hash = i;
        PLANSZE[i].czywygr = 8;
    }
    NadajWartosci(0);

    // PLANSZE[8515].Wypisz();

// Interface
    int aktplansza = 0, w, k;
    cout<<"Podawaj ruchy w formacie wiersz kolumna, czyli na przyklad 1 1 lub 1 2 \n\n";
    PLANSZE[aktplansza].Wypisz();

    while (!PLANSZE[aktplansza].CzyWygrana('X') && !PLANSZE[aktplansza].CzyWygrana('O'))
    {

        cout << "Podaj ruch: ";

        // cin.clear();
        // cin.ignore();
        cin >> w >> k;

        int pom = PLANSZE[aktplansza].Ruch(w, k);

        if(cin.fail() || pom == -1)
        do
        {
            // cin.clear();
            // cin.ignore();

            cout << "Nieprawidlowy ruch, podaj jeszcze raz: ";
            cin >> w >> k;
            pom = PLANSZE[aktplansza].Ruch(w, k);
        } while (cin.fail() || pom == -1);

        aktplansza = pom;
        
        cout << '\n';
        PLANSZE[aktplansza].Wypisz();
        if(PLANSZE[aktplansza].ileZaj == 9)
            break;

        aktplansza = PLANSZE[aktplansza].najlruch;
        PLANSZE[aktplansza].Wypisz();
    }

    cout<<"Koniec gry, ";
    if(PLANSZE[aktplansza].CzyWygrana('X'))
        cout << "wygral komputer";
    else if (PLANSZE[aktplansza].CzyWygrana('O'))
        cout << "wygral gracz";
    else cout << "gra zakonczona remisem";
// 

    return 0;
}