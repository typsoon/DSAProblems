#include<iostream>
#include<queue>

using namespace std;

constexpr int maxn = 5e4+2;

pair<int, int> pozycje[maxn];
int kulki[2*maxn];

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
    cin >> z;

    while (z--)
    {
        queue<int> ruchy;
        int n;

        cin >> n;
        wyzerujPozycje(n);

        for(int i = 1; i <= 2*n;i++)
            cin >> kulki[i];

        for(int aktPoz = 2*n; aktPoz > 0;aktPoz--)
        {
            if(pozycje[kulki[aktPoz]].second == 0)
            {
                pozycje[kulki[aktPoz]].second = aktPoz;
                continue;
            }

            if(pozycje[kulki[aktPoz]].first == 0)
            {
                pair<int, int> &aktPara = pozycje[kulki[aktPoz]];
                aktPara.first = aktPoz;

                int gdzieSwap = aktPara.first;

                while (aktPara.second != aktPara.first+1)
                {
                    if(kulki[aktPara.first+1] == kulki[aktPara.first+2])
                    {
                        swap(kulki[aktPara.first], kulki[aktPara.first+2]);

// Te 2 linijki sa niepotrzebne
                        pozycje[kulki[aktPara.first]].first--;
                        pozycje[kulki[aktPara.first]].second--;

                        aktPara.first += 2;
                    }
                    else
                    {
                        swap(kulki[aktPara.first], kulki[aktPara.first+1]);
                        
                        pozycje[kulki[aktPara.first]].second--;
                        aktPara.first += 1;

                        ruchy.push(gdzieSwap++);
                    }
                }
            }
        }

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