#include<iostream>
#include<algorithm>

using namespace std;

bool operator == (const string &a, const string &b)
{
    if(a.length() != b.length())
        return false;

    for(int i = 0; i < (int) a.length();i++)
        if(tolower(a[i]) != tolower(b[i]))
            return false;

    return true;
}

struct book
{
    string autor;
    string tytul;
};

// OK
void input(book &KS)
{
    cin >> KS.autor;

    getchar();

    getline(cin, KS.tytul);
}

// OK
void output(const book &KS)
{
    cout << KS.autor << ' ' << KS.tytul << '\n';
}

// OK
class dialekt
{
private:
    int kolejnosc[128];
    // -1 jak a > b, 0 jak a = b, 1 jak a < b
    int strcompare (const string &a, const string &b);
    
    friend istream& operator >>(istream &stream, dialekt &Dial);

public:
    dialekt()   {kolejnosc[' '] = -1;};
    bool operator() (const book &a, const book &b) 
    {
        int tmp = strcompare(a.autor, b.autor);
        if(tmp == 0)
            tmp = strcompare(a.tytul, b.tytul);
        
        return (tmp == 1);
    };
};

// OK
int dialekt::strcompare(const string &a, const string &b)
{
    for (int poz = 0; poz < (int) a.length() && poz < (int) b.length(); poz++)
    {
        if(kolejnosc[(int) a[poz]] != kolejnosc[(int) b[poz]])
            return (kolejnosc[(int) a[poz]] < kolejnosc[(int) b[poz]] ? 1 : -1);
    }

    if(a.length() != b.length())
        return (a.length() < b.length() ? 1 : -1);
    
    return 0;
}

// OK
istream& operator >>(istream &stream, dialekt &Dial)
{
    for(int i = 1; i <= 26;i++)
    {
        char pom;
        cin >> pom;
        Dial.kolejnosc[(int) tolower(pom)] = i;
        Dial.kolejnosc[(int) toupper(pom)] = i;
    }

    return stream;
}

class IleDanegoAutora
{
private:
    const string autor;
    
    int & liczba;
public:
    IleDanegoAutora(const string aut, int &num) : autor(aut), liczba(num) {}

// Aha ok tutaj jest blad
    void operator () (const book &a)  {liczba += (a.autor == this->autor);};
};


class NajmnDanegoAutora
{
private:
    const string autor;
public:
    NajmnDanegoAutora(const string aut) : autor(aut) {};

    bool operator ()(const book &Ks)    
    {
        return (Ks.autor == this->autor);
    }
};


int main()
{
    int z;
    cin >> z;

    while (z--)
    {
        int n, k;

        cin >> n >> k;

        book ksiazki[n];

        for_each(ksiazki, ksiazki+n, input);

        while (k--)
        {
            string autor;
            int ile = 0;

            dialekt AktDialekt;
            cin >> AktDialekt;

            cin >> autor;
            IleDanegoAutora IleAutora(autor, ile);
            
            cin >> autor;
            NajmnDanegoAutora MinAutora(autor);

            sort(ksiazki, ksiazki + n, AktDialekt);
            for_each(ksiazki, ksiazki + n, output);
            
            for_each(ksiazki, ksiazki + n, IleAutora);
            auto it = find_if(ksiazki, ksiazki + n, MinAutora);

            cout << ile << " " << (it == ksiazki + n ? "BRAK" : it->tytul) << '\n';
        }
    }


    return 0;
}