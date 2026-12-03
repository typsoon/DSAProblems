#include<bits/stdc++.h>
 
using namespace std;

// ok
class hashFunction
{
    private:
    const long long prime, mod;
 
    vector<long long> powers;

    public:
 
    const long long getMod() const {return mod;}
    void hashPref(const string& key, vector<long long> &pref) const;

    hashFunction(long long prime, long long mod, int length) : prime(prime), mod(mod), powers(length) 
    {
        powers[0] = 1;
        for (int i = 0; i < length; i++)
            powers[i+1] = (powers[i] * prime) % mod;
    };
};

// OK
// TODO: sprawdzić czy to, że to kopiuje vector nie jest za wolne
void hashFunction::hashPref(const string &key, vector<long long> &pref) const
{
    pref.resize(key.length()+1);
    pref[0] = 0;

    for (int i = 0; i < key.length(); i++)
        pref[i+1] = (pref[i] + ((long long)key[i] -65LL)*powers[i])%mod;
}


const hashFunction hFunc(26, 1e9+7, 1e4+10);
// const hashFunction hFunc(7753, 1e9+7);

// TODO: zmienić wszystko na long longi
void getAnswer(vector<vector<long long>> &hashesPref, const string &str, long long &same, long long &oneDiff, long long &twoDiff)
{
    hashesPref.push_back(vector<long long>());
    vector<long long> &prefs = hashesPref.back();
    hFunc.hashPref(str, prefs);

// returns the pos of first difference
    auto cmpSubstr = [&prefs](int start, int end, const vector<long long>& actPr) -> bool
    {
        return (prefs[end] - prefs[start] + hFunc.getMod())%hFunc.getMod() == (actPr[end] - actPr[start] + hFunc.getMod())%hFunc.getMod();
    };

    auto bins = [&](int l, int p, const vector<long long> &actPr) -> int
    {
        while (p > l)
        {
            int s = (p+l)/2;

            if (cmpSubstr(l-1, s, actPr))
                l = s+1;
            else p = s;
        }

        return p;
    };

    for (const vector<long long> &actPr : hashesPref)
    {
        if(&actPr == &prefs)
        continue;


        if (actPr.back() == prefs.back())
        {
            same++;
            continue;
        }

        int firstD = bins(1, prefs.size()-1, actPr);

        if (cmpSubstr(firstD, prefs.size()-1, actPr))
        {
            oneDiff++;
            continue;
        }

        int secondD = bins(firstD+1, prefs.size()-1, actPr);

        if (cmpSubstr(secondD, prefs.size()-1, actPr))
        {
            twoDiff++;
            continue;
        }
    }

    if (!(!same && !oneDiff && !twoDiff))
        hashesPref.pop_back();
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    int z;

    cin >> z;

    while (z--)
    {
        int n, k, m;
        cin >> n >> k;

        vector<vector<long long>> hashesPref(n);
        // hashesPref.reserve(3010);

        for (int i = 0; i < n; i++)
        {
            string temp;
            cin >> temp;

            hFunc.hashPref(temp, hashesPref[i]);
        }

        cin >> m;

        hashesPref.reserve(n+m);

        for (int i = 0; i < m; i++)
        {
            string temp;
            cin >> temp;

            long long same = 0;
            long long oneDiff = 0;
            long long twoDiff = 0;

            getAnswer(hashesPref, temp, same, oneDiff, twoDiff);

            cout << same << ' ' << oneDiff << ' ' << twoDiff << '\n';
        }
    }

    return 0;
}