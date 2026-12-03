#include<bits/stdc++.h>

using namespace std;

void wstawDlIposortuj(int ile, int max, vector<int> &doCzego)
{
    int prevSzer = 0;
    int aktSzer;
    for (int i = 0; i < ile; i++)
    {
        cin >> aktSzer;

        doCzego.push_back(aktSzer - prevSzer);
        prevSzer = aktSzer;
    }

    doCzego.push_back(max - aktSzer);

    sort(doCzego.begin(), doCzego.end());
}

long long IleNieMniejszych(long long odCzego, const vector<int> &szer, const vector<int> &wys)
{
    long long odp = 0;

    long long pozWWys = 0;
    long long pozSzer = szer.size()-1;

    for(;pozSzer != -1;pozSzer--)
    {
        // szer jest niepusty wiec pozWWys > -1
        while ((long long) szer[pozSzer] * wys[pozWWys] < odCzego)
        {
            pozWWys++;

            if(pozWWys == (long long) wys.size())
                return odp;    
        }

        odp += wys.size() - pozWWys;
    }

    return odp;
}

long long binsearchPoWyniku(long long cel, long long l, long long p, const vector<int> &szer, const vector<int> &wys)
{
    long long s;

    while (l != p)
    {
        s = (l+p+1)/2;

        if(IleNieMniejszych(s, szer, wys) < cel)
            p = s-1;
        else l = s;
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
        long long a,b,n,k;
        vector<int> szerCiec, wysCiec;

        cin >> a >> b >> n >> k;

        // Szerokosci
        wstawDlIposortuj(n, a, szerCiec);
        
        // Wysokosci
        wstawDlIposortuj(n, b, wysCiec);

        cout << binsearchPoWyniku(k, 0, a*b, szerCiec, wysCiec) << '\n';
    }
    
    return 0;
}