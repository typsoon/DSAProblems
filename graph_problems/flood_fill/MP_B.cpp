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


int doIluDojedziemyDFS(int w, int k, int maxWys, bool visited[][rozm])
{
    if(visited[w][k] || !czyWZakr(w, k) || drzewa[w][k] > maxWys)
        return 0;

    visited[w][k] = true;

    int odp = 1;

    odp += doIluDojedziemyDFS(w+1, k, maxWys, visited);
    odp += doIluDojedziemyDFS(w-1, k, maxWys, visited);
    odp += doIluDojedziemyDFS(w, k+1, maxWys, visited);
    odp += doIluDojedziemyDFS(w, k-1, maxWys, visited);

    return odp;
}

// spelnia jezeli mozna wykarczowac obszar o rozmiarze rozmObszar o najstarszym drzewie wieku maxWys
bool czySpelnia(int maxWys, int rozmObszar)
{
    bool visited[rozm][rozm];

    for(int w = 0; w < n;w++)
        for(int k = 0; k < m; k++)
            visited[w][k] = false;

    for(int w = 0; w < n;w++)
        for(int k = 0; k < m; k++)
            if(doIluDojedziemyDFS(w, k, maxWys, visited) >= rozmObszar)
                return true;

    return false;
}

int BinMinNajstarsze(int rozmObszar)
{
    int l = 0, p = MaxDrzewo;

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

        cin >> n >> m;

        cin >> rozmObszar;

        for(int w = 0; w < n; w++)
            for (int k = 0; k < m; k++)
                cin >> drzewa[w][k];


        cout << BinMinNajstarsze(rozmObszar) << '\n';
    }



    return 0;
}