#include<bits/stdc++.h>

using namespace std;

struct vertex
{
    vector<int> parents;

    bool lab;

    int cost = -1;
    int howManyChildreen = 0;
};

void solve(vector<vertex> &graph, int n, vector<vector<int>> &order, int &answer, bool startingFrom)
{
    queue<int> toEvaluate;
    
    // for (int i = n; i >= 1; i--)
    for (int i = 1; i <= n; i++)
    {
        if (graph[i].howManyChildreen == 0)
        {
            toEvaluate.push(i);
            graph[i].cost = (graph[i].lab != startingFrom);
        }
    }
    // cost
    
    while (!toEvaluate.empty())
    {
        int act = toEvaluate.front();
        toEvaluate.pop();
     
        answer = max(answer, graph[act].cost);
        order[graph[act].cost].push_back(act);

        for (int par : graph[act].parents)
        {
            graph[par].cost = max(graph[par].cost, graph[act].cost + (graph[act].lab != graph[par].lab));
            graph[par].howManyChildreen--;

            if (graph[par].howManyChildreen == 0)
                toEvaluate.push(par);
        }
    }
}

ostream &operator << (ostream& stream, const vector<vector<int>> &vec)
{
    for (const vector<int> &el : vec)
    {
        for (int q : el)
            stream << q << ' ';
    }
    stream << '\n';
    
    return stream;
}

void reset(vector<vertex> &graph, vector<vector<int>> &order, int n)
{
    order.clear();
    order.resize(n+10);

    for (auto &t : graph)
    {
        t.cost = -1;
        
        for (int par : t.parents)
            graph[par].howManyChildreen++;
    }
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int z;

    cin >> z;

    while (z--)
    {
        int n,m;

        cin >> n >> m;

        vector<vector<int>> order(n+10);
        int firstAns = 0;

        int secondAns = 0;

        vector<vertex> graph(n+10);

        for (int i = 1; i <= n; i++)
        {
            int temp;
            cin >> temp;   
            graph[i].lab = temp-1;
        }

        while (m--)
        {
            int before, after;

            cin >> before >> after;
            graph[before].parents.push_back(after);
            graph[after].howManyChildreen++;
        }


        solve(graph, n, order, firstAns, 0);

        reset(graph, order, n);

        solve(graph, n, order, secondAns, 1);

        if (secondAns <= firstAns)
            cout << order << secondAns << '\n';
        else
        {
            reset(graph, order, n);
            solve(graph, n, order, firstAns, 0);
            
            cout << order << firstAns << '\n';
        } 
    }
        

    return 0;
}