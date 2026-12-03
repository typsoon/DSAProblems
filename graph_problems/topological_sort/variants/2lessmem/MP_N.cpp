#include<bits/stdc++.h>

using namespace std;

struct vertex
{
    vector<int> childreen;

    bool lab;
    int cost = -1;

    bool visited() {return cost != -1;}
};

void solve(vector<vertex> &graph, int start, vector<vector<int>> &order, int &answer, bool startingFrom)
{
    // cost
    function<void(int)> DFS = [&](int ver)
    {
        if (graph[ver].visited())
            return;

        if (graph[ver].childreen.empty())
        {
            graph[ver].cost = graph[ver].lab != startingFrom;
            order[graph[ver].cost].push_back(ver);
            return;
        }

        for (int child : graph[ver].childreen)
        {
            DFS(child);
            graph[ver].cost = max(graph[ver].cost, graph[child].cost + (graph[child].lab != graph[ver].lab));
        }

        order[graph[ver].cost].push_back(ver);
    };

    DFS(start);
    answer = max(answer, graph[start].cost);
}

ostream &operator << (ostream& stream, vector<vector<int>> &vec)
{
    for (vector<int> &el : vec)
    {
        for (int q : el)
            stream << q << ' ';
    }
    stream << '\n';
    
    return stream;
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

        vector<vector<int>> firstOrder(n+10);
        int firstAns = 0;

        vector<vector<int>> secondOrder(n+10);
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
            graph[after].childreen.push_back(before);
        }


        for (int i = 1; i <= n; i++)
            solve(graph, i, firstOrder, firstAns, 0);

        for (auto &t : graph)
            t.cost = -1;

        for (int i = 1; i <= n; i++)
            solve(graph, i, secondOrder, secondAns, 1);
        

        if (firstAns < secondAns)
            cout << firstOrder << firstAns << '\n';
        else cout << secondOrder << secondAns << '\n';
    }
        

    return 0;
}
