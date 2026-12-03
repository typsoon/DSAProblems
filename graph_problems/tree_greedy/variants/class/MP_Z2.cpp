#include<bits/stdc++.h>

using namespace std;

class solver
{
private:
    vector<int> answer;
    vector<vector<int>> childreen;
    vector<bool> dangerous;
    vector<bool> exitAccess;
    vector<bool> stollen;
    vector<bool> visited;

    void secure(int what)
    {
        answer.push_back(what);
        dangerous[what] = false;
        exitAccess[what] = false;
    }
public:

    void solve(int vertex)
    {
        if (visited[vertex])
            return;
        visited[vertex] = true;

        for (int q : childreen[vertex])
            solve(q);

        if (stollen[vertex])
        {
            for (int q : childreen[vertex])
                if (exitAccess[q])
                    secure(q);
        }
        else
        {
            for (auto q : childreen[vertex])
            {
                if (dangerous[q] || stollen[q])
                    dangerous[vertex] = true;
                
                if (exitAccess[q])
                    exitAccess[vertex] = true;
            }

            if (exitAccess[vertex] && dangerous[vertex])
                secure(vertex);
        }
    }

    void output()
    {
        cout << answer.size() << ' ';
        for (int q : answer)
            cout << q << ' ';
        cout << '\n';    
    }

    solver(int n, int k)
    {
        childreen.resize(n);
        dangerous.resize(n, false);
        exitAccess.resize(n, false);
        stollen.resize(n, false);
        visited.resize(n, false);

        for (int i = 0; i < n; i++)
        {
            int num;
            cin >> num;
            if (num == 0)
                exitAccess[i] = true; 

            while (num--)
            {
                int temp;
                cin >> temp;
                
                childreen[i].push_back(temp);
            }
        }

        while (k--)
        {
            int temp;
            cin >> temp;
            if (exitAccess[temp])
            {
                cin >> temp;

                throw (string) "IMPOSSIBLE";
            }
            
            stollen[temp] = true;
        }
    };

    ~solver()
    {
        for (auto v : childreen)
            v.clear();
    }
};

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    int z;
    cin >> z;

    while (z--)
    {
        int n, k;
        cin >> n >> k;

        try
        {
            solver S(n, k);

            S.solve(0);
            S.output();
        }
        catch(string message)
        {
            cout << message << '\n';
        }
    }

    return 0;
}