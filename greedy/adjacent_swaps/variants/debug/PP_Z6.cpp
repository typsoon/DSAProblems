#include<iostream>
#include<queue>
#include<list>

using namespace std;

constexpr int maxn = 5e4+2;

pair<int, int> pozycje[maxn];
int kulki[2*maxn];
int skip[2*maxn];

list<int> KulkiList;

inline void UpdateSkip(int where)
{
    skip[where] += skip[where + skip[where]];
}

list<int>::iterator utyIter(int u)
{
    auto odp = KulkiList.begin();

    for(int i = 1; i < u;i++)
        odp++;

    return odp;
}

list<int>::iterator FindIter(int kulka)
{
    auto odp = KulkiList.begin();

    while (*odp != kulka)
        odp++;
    

    return odp;
}

void wyzerujPozycje(int n)
{
    for(int i = 1; i <= n;i++)
        pozycje[i] = {0, 0};
}

void wykonajRuch(int jaki)
{
    auto Iter = utyIter(jaki);
    auto IterPrzed = Iter++;

    swap(*IterPrzed, *Iter);
    
    auto IterPo = IterPrzed--;
    if(*IterPo == *IterPrzed)
    {
        KulkiList.erase(IterPrzed, ++IterPo);
    }
    // swap(*Iter, *(++Iter));

    auto ItPrzed = Iter++;

    if(*ItPrzed == *Iter)
    {
        auto l = ItPrzed, p = Iter;
        while (++l != KulkiList.begin() && *--l == *p)
        {
            l--;

            p++;
        }

        KulkiList.erase(l, p);
    }
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int z = 1;
    // cin >> z;

    while (z--)
    {
        queue<int> ruchy;
        int n;

        cin >> n;
        wyzerujPozycje(n);

        for(int i = 1; i <= 2*n;i++)
        {
            cin >> kulki[i];
            KulkiList.emplace_back(kulki[i]);
        }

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
                while (aktPoz > 1 && aktPara.second > aktPara.first + 1 && kulki[aktPoz-1] == kulki[aktPara.first+1])
                {
                    // Oznaczanie znikajacych jako odwiedzone i ustawianie dla nich skipa
                    pozycje[aktPoz-1].first = aktPara.first;
                    
                    skip[aktPoz-1] = 1 + skip[aktPoz];
                    skip[aktPara.first + 1] = 1;
                    UpdateSkip(aktPara.first+1);

                    // Dodanie usuwajacego swapa do ruchow i zmniejszenie aktPoz
                    wykonajRuch(aktPoz);
                    ruchy.push(aktPoz--);       
                    // aktPara.second--;             

                    // skipowanie
                    aktPara.first++;
                    UpdateSkip(aktPara.first+1);

                    if(skip[aktPara.first+1])
                        aktPara.first += skip[aktPara.first+1];
                }
                

                int gdzieSwap = aktPoz;

                // Ruszamy sie dopoki aktpara.first nie dojdzie do aktpara.second
                while (aktPara.second > aktPara.first+1)
                {
                    // Pomijanie usunietych kulek
                    // aktPara.first += skip[kulki[aktPara.first+1]];

                    // Jezeli jeszcze nie natrafilismy 2 razy
                    // if(pozycje[kulki[aktPara.first+1]].first == 0)
                    wykonajRuch(kulki[gdzieSwap]);
                    ruchy.push(gdzieSwap++);

//                  Ruszamy aktpara.first i pomijamy usuniete komorki ustawiajac aktpara.first na kulke przed pierwsza nieusunieta
                    aktPara.first++;
                    UpdateSkip(aktPara.first+1);

                    if(skip[aktPara.first+1])
                        aktPara.first += skip[aktPara.first+1];
                }
            }
        }   

        cout << ruchy.size() << '\n';
        while (!ruchy.empty())
        {
            cout << ruchy.front() << '\n';
            ruchy.pop();
        }
        // cout << '\n';
    }
    


    return 0;
}