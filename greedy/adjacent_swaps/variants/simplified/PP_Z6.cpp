#include<iostream>
#include<queue>

using namespace std;

constexpr int maxn = 5e4+5;

pair<int, int> pozycje[maxn];
int kulki[2*maxn];
int skip[2*maxn];

inline void UpdateSkip(int where)
{
    skip[where] += skip[where + skip[where]];
}

void wyzerujPozycje(int n)
{
    for(int i = 1; i <= n;i++)
        pozycje[i] = {0, 0};
}

void wyzerujSkip(int n)
{
    for(int i = 1; i <= n;i++)
        skip[i] = 0;
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int z = 0;
    cin >> z;
    // z=1;

    while (z--)
    {
        queue<int> ruchy;
        int n;

        cin >> n;
        wyzerujPozycje(n);
        wyzerujSkip(n);

        for(int i = 1; i <= 2*n;i++)
            cin >> kulki[i];

        for(int aktPoz = 2*n; aktPoz > 0;aktPoz--)
        {
            // Jezeli jeszcze nie natrafilismy
            if(pozycje[kulki[aktPoz]].second == 0)
            {
                pozycje[kulki[aktPoz]].second = aktPoz;
                continue;
            }


            // Jezeli natrafilismy raz
            if(pozycje[kulki[aktPoz]].first == 0)
            {
                // Ustawiamy first na aktPoz oraz aktpara.first na kulke przed pierwsza nieusunieta
                pair<int, int> &aktPara = pozycje[kulki[aktPoz]];

                UpdateSkip(aktPara.second+1);
                UpdateSkip(aktPoz+1);
                aktPara.first = aktPoz + skip[aktPoz+1];
       
                // Ustawianie skipa
                skip[aktPoz] = 1 + skip[aktPoz+1];
                skip[aktPara.second] = 1 + skip[aktPara.second+1];

                // Handling przypadku kiedy swapowanie usuwa nam kulki
                while (aktPoz > 1 && kulki[aktPoz-1] == kulki[aktPara.first+1])
                {
                    // Oznaczanie znikajacych jako odwiedzone i ustawianie dla nich skipa
                    pozycje[aktPoz-1].first = aktPara.first;
                    
                    skip[aktPoz-1] = 1 + skip[aktPoz];
                    skip[aktPara.first+1] = 1;
                    UpdateSkip(aktPara.first+1);

                    // Dodanie usuwajacego swapa do ruchow i zmniejszenie aktPoz
                    ruchy.push(aktPoz--);                    

                    aktPara.first++;

                    // skipowanie
                    UpdateSkip(aktPara.first);
                    aktPara.first += skip[aktPara.first];
                }
                

                int gdzieSwap = aktPoz;

                // Ruszamy sie dopoki aktpara.first nie dojdzie do aktpara.second
                while (aktPara.second > aktPara.first+1)
                {
                    // Pomijanie usunietych kulek
                    // aktPara.first += skip[kulki[aktPara.first+1]];

                    // Jezeli jeszcze nie natrafilismy 2 razy
                    // if(pozycje[kulki[aktPara.first+1]].first == 0)
                    ruchy.push(gdzieSwap++);

//                  Ruszamy aktpara.first i pomijamy usuniete komorki
                    aktPara.first++;

                    UpdateSkip(aktPara.first);
                    aktPara.first += skip[aktPara.first];
                }
            }
        }

        cout << '\n';
        cout << ruchy.size() << '\n';
        while (!ruchy.empty())
        {
            cout << ruchy.front() << ' ';
            ruchy.pop();
        }
        cout << '\n';
    }
    


    return 0;
}