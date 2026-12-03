#include<bits/stdc++.h>

using namespace std;

constexpr int maxn = 1e6;

vector<int> answer;
vector<vector<int>> children(maxn);
vector<bool> dangerous(maxn);
vector<bool> exitAccess(maxn);
vector<bool> stollen(maxn);
vector<bool> visited(maxn);

void inputAndPreprocess(int n, int k)
{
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
            
            children[i].push_back(temp);
        }
    }

    while (k--)
    {
        int temp;
        cin >> temp;
        if (exitAccess[temp])
        {
            while (k--)
                cin >> temp;
            
            throw (string) "IMPOSSIBLE";
        }
        
        stollen[temp] = true;
    }
}

void secure(int what)
{
    answer.push_back(what);
    dangerous[what] = false;
    exitAccess[what] = false;
}

void solve(int vertex)
{
    if (visited[vertex])
        return;
    visited[vertex] = true;

    for (int q : children[vertex])
        solve(q);

    if (stollen[vertex])
    {
        for (int q : children[vertex])
            if (exitAccess[q])
                secure(q);
    }
    else
    {
        for (auto q : children[vertex])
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

void output(const vector<int> &answer)
{
    cout << answer.size() << ' ';
    for (int q : answer)
        cout << q << ' ';
    cout << '\n';
}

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

        // children = vector<int>(n,0);
        // dangerous = vector<bool>(n, 0);
        // exitAccess = vector<bool>(n, 0);
        // stollen = vector<bool>(n, 0);
        // degree = vector<int>(n, 0);
        
        for (int i = 0; i < n;i++)
            children[i].clear();

        for (int i = 0; i < n; i++)
        {
            dangerous[i] = false;
            exitAccess[i] = false;
            stollen[i] = false;
            visited[i] = false;
        }
        
        try
        {
            inputAndPreprocess(n, k);
        }
        catch(string message)
        {
            cout << message << '\n';
            continue;
        }

        solve(0);
        output(answer);
        answer.clear();
    }

    return 0;
}