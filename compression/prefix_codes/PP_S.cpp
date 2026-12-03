#include<iostream>
#include<fstream>
#include<map>

using namespace std;

class KodyiLitery
{
public:
    string LittoK[255];
    map<string, int> KodtoL;

    KodyiLitery(map<string, int> KodToLitera);
};

KodyiLitery::KodyiLitery(map<string, int> KodToLitera)
{
    KodtoL = KodToLitera;
    for(auto q:KodtoL)
        LittoK[q.second] = q.first;
}

KodyiLitery OdSzyfr({
{"1110", 'a'},
{"10111", 'c'},
{"1001", 'e'},
{"1000110", 'g'},
{"1100", 'i'},
{"00011", 'k'},
{"1000000", 'm'},
{"1010", 'o'},
{"100001001", 'q'},
{"11011", 's'},
{"111111", 'u'},
{"11110", 'w'},
{"10110", 'y'},
{"0111", ' '},
{"0011", '\n'},
{"1000111", 'b'},
{"10000111", 'd'},
{"1000100", 'f'},
{"1000101", 'h'},
{"111110", 'j'},
{"1000001", 'l'},
{"0101", 'n'},
{"00010", 'p'},
{"0100", 'r'},
{"11010", 't'},
{"100001000", 'v'},
{"10000101", 'x'},
{"0010", 'z'},
{"0110", '.'}
});

int StrTo8bit(string &wyraz)
{
    int liczba = 0;

    for(int i = 0;i < 8;i++)
    {
        liczba *= 2;

        if(wyraz[i] == '1')
            liczba += 1;
    }

    wyraz = wyraz.substr(8);

    return liczba;
}

string bajtToString(unsigned char bajt, int licznik)
{
    if(licznik == 8)
        return "";

    licznik++;

    if(bajt % 2)
        return bajtToString(bajt/2, licznik) + "1";
    else return bajtToString(bajt/2, licznik) + "0";
}

void szyfruj(ifstream &input, ofstream &output)
{
    char aktznak;
    string ciag = "";

    int licznik = 0;

    while(true)
    {
        aktznak = input.get();
        if(aktznak == EOF)
            break;

        ciag += OdSzyfr.LittoK[(int) aktznak];

        if(ciag.length() >= 8)
        {
            if(!(licznik++ % 21))
                cout<<'\n';

            int x = StrTo8bit(ciag);

            cout << (int)x << ' ';
            char c = (char) x;

            output.write(&c, 1);
        }

            // cout << pom <<'\n';
    }

    while((ciag.length() % 8) != 0)
        ciag += "0";

    while(!ciag.empty())
    {
        int x = StrTo8bit(ciag);

        cout << (int)x << '\n';
        char c = (char) x;

        output.write(&c, 1);
    }
}


void ROZszyfruj(ifstream &input, ofstream &output)
{
    string ciag = "";
    string aktSprawdzany = "";

    while(true)
    {
        char aktbajt;
        input.read(&aktbajt, 1);
        
        if(input.eof())
            break;

        if(aktbajt > 0)
            ciag += bajtToString(aktbajt, 0);
        else ciag += bajtToString(aktbajt + (1 << 8), 0);

        while (aktSprawdzany.length() < ciag.length())
        {
            aktSprawdzany.push_back(ciag[aktSprawdzany.length()]);

            char found = OdSzyfr.KodtoL[aktSprawdzany]; 
            if(found)
            {
                output << found;
                
                ciag = ciag.substr(aktSprawdzany.length());
                aktSprawdzany.clear();
            }
        }
    }
    
}

// int main()
int main(int n, char *tab[])
{
    // int n = 4;
    // char *tab[] = {"", "zaszyfrowany", "odszyfrowany", "2"};

    if(n < 4)
        return 0;

    ifstream input;
    ofstream output;
    if(tab[3][1] == '1')
    {
        input.open((string) string(tab[1]));
        output.open((string) string(tab[2]), ofstream::binary);
    }
    else 
    {
        input.open((string) string(tab[1]), ifstream::binary);
        output.open((string) string(tab[2]));
    }
    
    if(input.bad())
        return 0;

    if(output.bad())
        return 0;

    switch (tab[3][0])
    {
    case '1':
        szyfruj(input, output);
        break;
    
    case '2':
        ROZszyfruj(input, output);
    }

    input.close();
    output.close();

    return 0;
}