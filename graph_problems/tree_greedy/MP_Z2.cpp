#include<bits/stdc++.h>

using namespace std;

enum state
{
    ordinary = 0,
    stolen = 1,
    dangerous = 2,
    secured = 3,
    exitAccess = 4
};

vector<int> answer; 
queue<int> toEvaluate;
vector<vector<int>> tree;
// vector<bool> stolen;
// vector<bool> secured;
vector<state> vertexStates;
vector<int> degree;

void inputAndPreprocess(int n, int k)
{
    for (int i = 0; i < n; i++)
    {
        int num;
        cin >> num;
        if (num == 0)
        {
            toEvaluate.push(i);
            vertexStates[i] = exitAccess; 
        }
        degree[i] += num;

        while (num--)
        {
            int temp;
            cin >> temp;
            
            degree[temp]++;
            
            tree[i].push_back(temp);
            tree[temp].push_back(i);
        }
    }

    for (int i = 0; i < k; i++)
    {
        int temp;
        cin >> temp;
        if (vertexStates[temp] == exitAccess)
            throw (string) "IMPOSSIBLE";
        
        vertexStates[temp] = stolen;
    }
}

void solve()
{
    while (!toEvaluate.empty())
    {
        if (vertexStates[toEvaluate.front()] == stolen)
        {
            for (int q : tree[toEvaluate.front()])
                if (vertexStates[q] == ordinary)
                    vertexStates[q] = dangerous;
        }
        else if (vertexStates[toEvaluate.front()] != secured)
        {
            int dangCount = 0;
            for (int q : tree[toEvaluate.front()])
            {
                if (vertexStates[q] == dangerous || vertexStates[q] == stolen)
                {
                    dangCount++;
                    if (vertexStates[stolen] && vertexStates[toEvaluate.front()] == exitAccess)
                        dangCount++;
                }
                
                if (dangCount >= 2)
                {
                    answer.push_back(toEvaluate.front());
                    vertexStates[toEvaluate.front()] = secured;
                    break;
                }
            }
        }

        bool isSecure = true;
        for (int q : tree[toEvaluate.front()])
        {
            if (vertexStates[q] != secured)
                isSecure = false;

            if (vertexStates[q] == ordinary && vertexStates[toEvaluate.front()] == exitAccess)
                vertexStates[q] = exitAccess;

            if (degree[q])
            {
                degree[q]--;
                if (degree[q] == 1)
                    toEvaluate.push(q);
            }
        }

        if (isSecure)
            vertexStates[toEvaluate.front()] = secured;

        degree[toEvaluate.front()]--;
        toEvaluate.pop();
    }
}

void output()
{
    cout << answer.size() << ' ';
    for (int q : answer)
        cout << q << ' ';
    cout << '\n';    
}

int main()
{
    int z;
    cin >> z;

    while (z--)
    {
        int n, k;
        cin >> n >> k;

        answer.clear();
        toEvaluate = queue<int>();
        tree = vector<vector<int>>(n);
        degree = vector<int>(n, 0);
        vertexStates.clear();
        vertexStates.resize(n, ordinary);

        try
        {
            inputAndPreprocess(n, k);
        }
        catch(string message)
        {
            cout << message << '\n';
            continue;
        }

        solve();
        output();
    }

    return 0;
}