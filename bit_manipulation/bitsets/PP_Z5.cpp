#include<iostream>

using namespace std;

class bitset
{
private:
    unsigned long long StrNaBit(string &ciag, int poz);
public:
    short int rozmiar;
    unsigned long long * tab;//[(int) (1e4/64)+1];
    void Construct(string &ciag);

    ~bitset();
};

unsigned long long bitset::StrNaBit(string &ciag, int poz)
{
    unsigned long long odp = 0;

    for(int i = poz; i < (int)ciag.length() && i < poz + 64;i++)
    {
        odp *= 2;

        if(ciag[i] == '1')
            odp++;
    }

    return odp;
}

void bitset::Construct(string &ciag)
{
    // Sufit z ciag.length()/64    
    rozmiar = ((ciag.length()-1)/64)+1;
    tab = new unsigned long long[rozmiar];

    for(int i = 0; i < (int) ciag.length();i += 64)
        tab[i/64] = StrNaBit(ciag, i);
}

bitset::~bitset()
{
    delete[] tab;
}


constexpr int maxn = 300;
constexpr int MOD = 1000;
constexpr int RozmiarSlowa = 20;
constexpr int JakDuzaTabJedynek = (1<<RozmiarSlowa)+1;
constexpr int same1 = (1 << RozmiarSlowa) - 1;
int IleJedynekWShort[JakDuzaTabJedynek];
bitset pracownicy[maxn];
// bitset * pracownicy;

int IleJedynekWLongu(unsigned long long liczba)
{
    int odp = 0;

    while (liczba)
    {
        odp += IleJedynekWShort[(liczba & same1)];
        liczba >>= RozmiarSlowa;
    }

    return odp;
}


int Ile1WKoniunkcji(int pozA, int pozB)
{
    int odp = 0;

    for(int i = 0;i < pracownicy[pozA].rozmiar;i++)
        odp += IleJedynekWLongu(pracownicy[pozA].tab[i] & pracownicy[pozB].tab[i]);

    return odp;
}

// Na tytul Uniwersalnego Pracownika zasluguje pracownik, ktory ma co najmniej t wspolnych specjalizacji z co najmniej u innymi pracownikami firmy
int ileUniwersalnych(int n, int t, int u)
{
    int odp = 0;
    int zIlomaDziala[n] = {0};

    for(int l = 0; l < n;l++)
    {
        for(int r = l+1;r < n;r++)
        {
            if(Ile1WKoniunkcji(l, r) >= t)
            {
                zIlomaDziala[l]++;
                zIlomaDziala[r]++;
            }
        }

        if(zIlomaDziala[l] >= u)
            odp++;
    }

    return odp;
}

int power(int a, int b)
{
    int odp = 1;
    int base = a % MOD;

    while (b)
    {
        if(b % 2)
            odp = (odp * base) % MOD;

        base = (base*base) % MOD;
        b /= 2;
    }
    
    return odp;
}

string Dodaj0JesliTrzeba(int liczba)
{
    string odp = to_string(liczba);

    while (odp.length() < 3)
    {
        odp = "0"+odp;
    }
    
    return odp;
}

void PrepTabJedynek()
{
    int ile1wAkt;

    for(int i = 0; i < JakDuzaTabJedynek; i++)
    {
        ile1wAkt = 0;
        int pom = i;

        while (pom)
        {
            if(pom % 2)
                ile1wAkt++;
            
            pom /= 2;
        }
        
        IleJedynekWShort[i] = ile1wAkt;
    }
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    PrepTabJedynek();

    int z;
    cin >> z;

    int n, m, t, u, k;

    while (z--)
    {
        cin >> n >> m >> t >> u >> k;

        string pomstr;
        // pracownicy = new bitset[n];

        for(int i = 0; i < n; i++)
        {
            cin >> pomstr;
            pracownicy[i].Construct(pomstr);
        }

        int ileUniwer = ileUniwersalnych(n, t, u);

        cout << ileUniwer << ' ' << Dodaj0JesliTrzeba(power(ileUniwer, k)) << '\n';
    
        // delete[] pracownicy;
    }

    return 0;
}