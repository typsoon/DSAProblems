#include<iostream>
#include<queue>
#include<list>

using namespace std;

constexpr int maxn = 5e4+5;

pair<list<int>::iterator, list<int>::iterator> pozycje[maxn];
list<int> kulki;

void wyzerujPozycje(int n)
{
    for(int i = 1; i <= n;i++)
        pozycje[i] = {kulki.begin(), kulki.begin()};
}

void usunZListy(list<int>::iterator Co)
{
    auto PrzedCo = Co++;
    kulki.erase(PrzedCo, Co); 
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int z = 1;
    cin >> z;

    while (z--)
    {
        queue<int> ruchy;
        int n;

        cin >> n;

        kulki.clear();
        kulki.emplace_back(-1);
        wyzerujPozycje(n);
        
        for(int i = 1; i <= 2*n;i++)
        {
            int pom;
            cin >> pom;
            kulki.emplace_back(pom);
        }

        int KtoraPoz = 2*n;
        auto aktPoz = kulki.end();
        aktPoz--;
        
        for(;aktPoz != kulki.begin();KtoraPoz--)
        {
            // Jezeli jeszcze nie natrafilismy
            if(pozycje[*aktPoz].second == kulki.begin())
            {
                pozycje[*aktPoz].second = aktPoz;
                aktPoz--;
                continue;
            }

            // Jezeli natrafilismy raz
            if(pozycje[*aktPoz].first == kulki.begin())
            {
                // Ustawiamy first na aktPoz oraz aktpara.first na kulke przed pierwsza nieusunieta
                pair<list<int>::iterator, list<int>::iterator> &aktPara = pozycje[*aktPoz];                
                aktPara.first = aktPoz;
                
                auto l = aktPoz, p = aktPoz;
                l--;p++;

                while(l != kulki.begin() && *l == *p)
                {
                    usunZListy(l--);
                    usunZListy(p++);

                    ruchy.push(KtoraPoz);
                    KtoraPoz--;
                }

                int gdzieSwap = KtoraPoz;

                auto temp = aktPoz;
                while (++temp != aktPara.second)
                {
                    //Handling przypadku kiedy swapy usuwaja poprzednie kulki
                    ruchy.push(gdzieSwap++);
                }

                usunZListy(aktPoz--);
                usunZListy(aktPara.second);
            }
        }

        cout << '\n';
        cout << ruchy.size() << '\n';
        while (!ruchy.empty())
        {
            // cout << ruchy.front() << '\n';
            cout << ruchy.front() << ' ';
            ruchy.pop();
        }
        cout << '\n';
    }
    


    return 0;
}