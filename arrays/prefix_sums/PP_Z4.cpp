#include<iostream>
#include<vector>

using namespace std;

string slowo;
pair<char, char> aktznaki;

// Policz odpowiedz dla przedzialu zawierajacego tylko 2 rozne literki
int PolDlaDobrPrz(int pocz, int PoKoncu)
{
//  (liczba wystapien znaku aktznaki.second od pocz do aktpoz) - (liczba wystapien znaku aktznaki.first od pocz do aktpoz)
    int val = 0;
    int odp = 0;

    // PierwWyst[i] = {pierwsze wystapienie val = -i, pierwsze wystapienie val = i}
    vector<vector<int>> PierwWyst;
    PierwWyst.push_back(vector<int>(2, pocz-1));

    for(int aktpoz = pocz;aktpoz < PoKoncu;aktpoz++)
    {
        if(slowo[aktpoz] == aktznaki.second)
            val++;
        else val--;
    
//      Jezeli val ani -val jeszcze nie wystapilo
        if(abs(val) > PierwWyst.size()-1)
            PierwWyst.push_back(vector<int>(2,-2));

//      Jezeli val jeszcze nie wystapilo
        if(PierwWyst[ abs(val) ][ (val > 0) ] == -2)
            PierwWyst[ abs(val) ][ (val > 0) ] = aktpoz;
        else odp = max(odp, aktpoz - PierwWyst[ abs(val) ][ (val > 0) ]);
   }

    return odp;
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    int z;
    cin >> z;
    
    while (z--)
    {
        int odp = 1;
        cin >> slowo;

        int PozPoczBloku = 0;
        int DlAktSpojny = 1;
        aktznaki.first = 0;
        aktznaki.second = slowo[0];

        for(int aktpoz = 1; aktpoz < (int)slowo.length();aktpoz++)
        {
            if(slowo[aktpoz] != aktznaki.first && slowo[aktpoz] != aktznaki.second)
            {
                odp = max(odp, PolDlaDobrPrz(PozPoczBloku, aktpoz));

                PozPoczBloku = aktpoz - DlAktSpojny;

                aktznaki.first = slowo[aktpoz-1];
                aktznaki.second = slowo[aktpoz];
            }


            if(slowo[aktpoz] == slowo[aktpoz-1])
                DlAktSpojny++;
            else DlAktSpojny = 1;
        }

        odp = max(odp, PolDlaDobrPrz(PozPoczBloku, slowo.length()));


        cout << odp << '\n';
    }


    return 0;
}