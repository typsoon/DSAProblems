#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <numeric>

using namespace std;

int log2(int n)
{
    int init_n = n;

    int res = 0;
    while (n >>= 1)
        ++res;

    if (res != __lg(init_n))
    {
        cout << "ERROR " << init_n << " " << res << " " << __lg(n);
        exit(EXIT_FAILURE);
    }

    return res;
}

struct krawedz
{
    int v;
    array<int, 8> permutacja;
    krawedz(int _v, array<int, 8> _p) : v(_v), permutacja(_p) {}
};

array<int, 8> odwrocpermutacje(array<int, 8> c)
{
    array<int, 8> odwrocona = {};
    for (int i = 0; i < 8; i++)
    {
        odwrocona[c[i]] = i;
    }
    return odwrocona;
};

array<int, 8> skladajpermutacje(const array<int, 8> &a, const array<int, 8> &b)
{
    array<int, 8> wynik = {};
    for (int i = 0; i < 8; i++)
    {
        wynik[i] = b[a[i]];
    }
    return wynik;
}

void dodajkrawedz(vector<vector<krawedz>> &adj, int parent, int child, const array<int, 8> &a)
{
    adj[parent].push_back(krawedz(child, a));
    adj[child].push_back(krawedz(parent, odwrocpermutacje(a)));
}

class DrzewoPrzedzialowe
{
public:
    vector<array<int, 8>> drzewo;
    int rozmiar;
    vector<int> first_from, last_from;

    DrzewoPrzedzialowe(int n)
    {
        // rozmiar = 2 << (log2(n - 1) + 1);
        rozmiar = 2 << (log2(2 * (n - 1)) + 1 - (__builtin_popcount(2 * (n - 1)) == 1));

        drzewo.resize(rozmiar);
        for (auto &d : drzewo)
        {
            iota(d.begin(), d.end(), 0);
        }
        first_from.resize(n, -1);
        last_from.resize(n, -1);
    }

    void aktualizuj(int pozycja, const array<int, 8> &wartosc)
    {
        pozycja += rozmiar / 2;
        drzewo[pozycja] = wartosc;
        while (pozycja > 1)
        {
            pozycja /= 2;
            drzewo[pozycja] = skladajpermutacje(drzewo[pozycja * 2], drzewo[pozycja * 2 + 1]);
        }
    }

    array<int, 8> zapytanie(int left, int right)
    {
        left += rozmiar / 2;
        right += rozmiar / 2;

        if (right < left)
        {
            array<int, 8> ans = {};
            iota(ans.begin(), ans.end(), 0);
            return ans;
        }

        if (right == left)
        {
            return drzewo[left];
        }

        auto left_val = drzewo[left];
        auto right_val = drzewo[right];

        while (left / 2 != right / 2)
        {
            if (left % 2 == 0)
            {
                left_val = skladajpermutacje(left_val, drzewo[left + 1]);
            }

            if (right % 2 == 1)
            {
                right_val = skladajpermutacje(drzewo[right - 1], right_val);
            }

            left /= 2;
            right /= 2;
        }

        return skladajpermutacje(left_val, right_val);
    }
};

void eulerDFS(int v, int parent, vector<vector<krawedz>> &graf, DrzewoPrzedzialowe &drzewo, int &index)
{
    drzewo.first_from[v] = index;
    for (const krawedz &k : graf[v])
    {
        if (k.v != parent)
        {
            drzewo.aktualizuj(index++, k.permutacja);
            eulerDFS(k.v, v, graf, drzewo, index);
            drzewo.aktualizuj(index++, odwrocpermutacje(k.permutacja));
        }
    }
    drzewo.last_from[v] = index;
}

int main()
{
    int z;
    cin >> z;
    while (z--)
    {
        int n;
        cin >> n;
        vector<vector<krawedz>> graf(n);
        for (int i = 1; i < n; i++)
        {
            int p;
            cin >> p;
            array<int, 8> b = {};
            for (int j = 0; j < 8; j++)
            {
                cin >> b[j];
                b[j]--;
            }
            dodajkrawedz(graf, p - 1, i, b);
        }
        DrzewoPrzedzialowe drzewo(n);
        int index = 0;
        eulerDFS(0, -1, graf, drzewo, index);

        int q;
        cin >> q;
        while (q--)
        {
            int typ;
            cin >> typ;
            if (typ == 1)
            {
                int v;
                cin >> v;
                v--;
                array<int, 8> nowa_permutacja = {};
                for (int j = 0; j < 8; j++)
                {
                    cin >> nowa_permutacja[j];
                    nowa_permutacja[j]--;
                }
                drzewo.aktualizuj(drzewo.first_from[v] - 1, nowa_permutacja);
                drzewo.aktualizuj(drzewo.last_from[v], odwrocpermutacje(nowa_permutacja));
            }
            else if (typ == 2)
            {
                int u, v;
                cin >> u >> v;
                u--;
                v--;
                array<int, 8> wynik;
                int u_first_fr = drzewo.first_from[u];
                int v_first_fr = drzewo.first_from[v];

                if (u_first_fr < v_first_fr)
                {
                    wynik = drzewo.zapytanie(u_first_fr, v_first_fr - 1);
                }
                else
                {
                    wynik = odwrocpermutacje(drzewo.zapytanie(v_first_fr, u_first_fr - 1));
                }

                for (int x : wynik)
                {
                    cout << x + 1 << " ";
                }
                cout << endl;
            }
        }
    }
}