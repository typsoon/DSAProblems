#include<iostream>
#include<queue>
#include<list>

using namespace std;

constexpr int maxn = 5e4+2;

pair<int, int> pozycje[maxn];
int kulki[2*maxn];
int skip[2*maxn];

list<int> KulkiList;

list<int>::iterator utyIter(int u)
{
    auto odp = KulkiList.begin();

    for(int i = 1; i < u;i++)
        odp++;

    return odp;
}

void wyzerujPozycje(int n)
{
    for(int i = 1; i <= n;i++)
        pozycje[i] = {0, 0};
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int z = 0;
    // cin >> z;
    z=1;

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
                // Ustawiamy first na aktPoz
                pair<int, int> &aktPara = pozycje[kulki[aktPoz]];
                aktPara.first = aktPoz;
                while (pozycje[kulki[aktPara.first+1]].first)
                    aktPara.first++;

                int gdzieSwap = aktPara.first;

                // Handling przypadku gdy zamiana usuwa kulki
                while (aktPoz > 1 && kulki[aktPoz-1] == kulki[aktPara.first+1])
                {
                    ruchy.push(gdzieSwap--);
                    
                    pozycje[kulki[aktPoz-1]].first = aktPoz;

                    aktPoz--;
                    aktPara.first++;
                    while (pozycje[kulki[aktPara.first+1]].first)
                        aktPara.first++;
                }
                

                // Ruszamy sie dopoki aktpara.first nie dojdzie do aktpara.second
                while (aktPara.second > aktPara.first+1)
                {
                    // Jezeli jeszcze nie natrafilismy 2 razy
                    if(pozycje[kulki[aktPara.first+1]].first == 0)
                    {
                        auto Iter = utyIter(gdzieSwap);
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
                            while (l != KulkiList.begin() && *l == *p)
                            {
                                l--;
                                p++;
                            }

                            KulkiList.erase(ItPrzed, ++Iter);
                        }

                        ruchy.push(gdzieSwap++);
                    }

//                  Ruszamy aktpara.first
                    aktPara.first++;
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