#include<bits/stdc++.h>

using namespace std;

constexpr int rozm = 2e3;
constexpr int MaxDrzewo = 1e6;

int drzewa[rozm][rozm];

int n, m;

inline bool czyWZakr(int w, int k)
{
    return (w >= 0 && w < n && k >= 0 && k < m);
}

// spelnia jezeli mozna wykarczowac obszar o rozmiarze rozmObszar o najstarszym drzewie wieku maxWys
bool czySpelnia(int maxWys, int rozmObszar)
{
    bool visited[rozm][rozm];
    for(int w = 0; w < n;w++)
        for(int k = 0; k < m; k++)
            visited[w][k] = false;


    function<int(int, int)> DFS = [&](int w, int k) -> int
    {
        if(visited[w][k] || !czyWZakr(w, k) || drzewa[w][k] > maxWys)
            return 0;

        visited[w][k] = true;

        int odp = 1;

        odp += DFS(w+1, k);
        odp += DFS(w-1, k);
        odp += DFS(w, k+1);
        odp += DFS(w, k-1);

        return odp;
    };

    for(int w = 0; w < n;w++)
        for(int k = 0; k < m; k++)
            if(DFS(w, k) >= rozmObszar)
                return true;

    return false;
}

int BinMinNajstarsze(int rozmObszar, int MAX)
{
    int l = 0;
    // int p = MaxDrzewo;
    int p = MAX;

    int s;

    while (l != p)
    {
        s = (l+p)/2;

        if (!czySpelnia(s, rozmObszar))
            l = s+1;
        else p = s;
    }

    return l;
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    int z;

    cin >> z;

    while (z--)
    {
        int rozmObszar;
        int MAX = -1;

        cin >> n >> m;

        cin >> rozmObszar;

        for(int w = 0; w < n; w++)
            for (int k = 0; k < m; k++)
            {
                cin >> drzewa[w][k];
                MAX = max(drzewa[w][k], MAX);
            }

        cout << BinMinNajstarsze(rozmObszar, MAX) << '\n';
    }



    return 0;
}