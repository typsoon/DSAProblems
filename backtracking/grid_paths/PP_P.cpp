#include<iostream>
#include<vector>

using namespace std;

// n to wiersze a m kolumny
int n, m;
int k,c;

int x_1, y_1;
int serX, serY;

int czapki;
vector<pair<int, int>> aktdroga;
vector<pair<int, int>> przyklodp;

char PLANSZA[17][17];
bool visited[17][17];

void unvisit(int wiersz, int kolumna)
{
    // if(przyklodp.empty())
    aktdroga.pop_back();
    visited[wiersz][kolumna] = false;

    if(PLANSZA[wiersz][kolumna] == 'K')
        czapki++;
    else if(PLANSZA[wiersz][kolumna] == 'C')
        czapki--;
}

int BackTrack(int wiersz, int kolumna)
{
//  Czy odwiedzony
    // if(visited[wiersz][kolumna] == true)
    //     return 0;
// 

    visited[wiersz][kolumna] = true;

// Czy sciana
    if(PLANSZA[wiersz][kolumna] == -1)
        return 0;
// 

    // if(przyklodp.empty())
    aktdroga.push_back({wiersz, kolumna});

// Czy czapka
    if(PLANSZA[wiersz][kolumna] == 'C')
        czapki++;
// 

// Czy kot
    if(PLANSZA[wiersz][kolumna] == 'K')
    {
        czapki--;

        if(czapki < 0)
        {
            unvisit(wiersz, kolumna);
            return 0;
        }        
    }
// 

// czy ser
    if(wiersz == serX && kolumna == serY)
    {
        if(przyklodp.empty())
            przyklodp = aktdroga;
        
        unvisit(wiersz, kolumna);
        return 1;
    }
// 

    int odp = 0;

    // odp += BackTrack(wiersz +1, kolumna);
    // odp += BackTrack(wiersz, kolumna +1);
    // odp += BackTrack(wiersz -1, kolumna);
    // odp += BackTrack(wiersz, kolumna -1);

    if(!visited[wiersz +1][kolumna])
        odp += BackTrack(wiersz +1, kolumna);

    if(!visited[wiersz][kolumna +1])
         odp += BackTrack(wiersz, kolumna +1);
   
    if(!visited[wiersz -1][kolumna])
        odp += BackTrack(wiersz -1, kolumna);
    
    if(!visited[wiersz][kolumna -1])
        odp += BackTrack(wiersz, kolumna -1);

    unvisit(wiersz, kolumna);
    return odp;
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    int z;
    cin >> z;

    while (z--)
    {
        cin >> n >> m;
        cin >> k >> c;

        cin >> x_1 >> y_1;
        cin >> serX >> serY;

// Dodanie sciany na krawedziach
        for(int wie = 1;wie <= n; wie++)
        {
            PLANSZA[wie][0] = -1; 
            PLANSZA[wie][m+1] = -1; 
        }

        for(int kol = 1;kol <= m; kol++)
        {
            PLANSZA[0][kol]= -1; 
            PLANSZA[n+1][kol] = -1; 
        }
// 

// Wczyt
        int liczba, kolor;
        czapki = 0;
        przyklodp.clear();
        aktdroga.clear();

         for(int wiersz = 1; wiersz <= n; wiersz++)
            for(int kolumna = 1; kolumna <= m; kolumna++)
            {
                visited[wiersz][kolumna] = false;
                PLANSZA[wiersz][kolumna] = 0;

                cin >> liczba;
                if((liczba & (1 << k)) != 0)
                    PLANSZA[wiersz][kolumna] = -1;
            }

         for(int wiersz = 1; wiersz <= n; wiersz++)
            for(int kolumna = 1; kolumna <= m; kolumna++)
            {
                cin >> kolor;

                if(PLANSZA[wiersz][kolumna] == -1)
                    continue;
                    
                if(kolor == 0)
                    PLANSZA[wiersz][kolumna] = 'C';
                else if (kolor == c)
                    PLANSZA[wiersz][kolumna] = 'K';
                else PLANSZA[wiersz][kolumna] = 0;
            }
//

        int ile = BackTrack(x_1, y_1);

//      Wypis
        if(ile == 0)
            cout<<"NIE\n";
        else
        {
            cout << "TAK " << ile << '\n';
            
            cout << przyklodp.size() << '\n';
            cout << przyklodp.front().first << " " <<  przyklodp.front().second;

            for(size_t i = 1;i < przyklodp.size();i++)
                cout << ", " << przyklodp[i].first << " " << przyklodp[i].second;

            cout << '\n';
        }
// 
    }
    


    return 0;
}