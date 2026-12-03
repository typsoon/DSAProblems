#include<bits/stdc++.h>

using namespace std;

struct edge
{
    int distToBegin;
    int leadsTo;
    int cost;

    edge(int distToBegin, int leadsTo, int cost) : distToBegin(distToBegin), leadsTo(leadsTo), cost(cost) {};
};


// -2 means unvisited, dist[0] = -1

void BFS(edge start, vector<vector<edge>> &graph, vector<int> &dist)
{
    queue<edge> edgesToEvaluate;
    edgesToEvaluate.push(start);

    while (!edgesToEvaluate.empty())
    {
        edge ed = edgesToEvaluate.front();
        edgesToEvaluate.pop();

// Continue if visited
        if (dist[ed.leadsTo] > -2)
            continue;

        if (ed.cost == 1)
        {
            dist[ed.leadsTo] = ed.distToBegin + ed.cost;
            
            for (edge tempEdge : graph[ed.leadsTo])
                edgesToEvaluate.push(
                    edge(dist[ed.leadsTo], tempEdge.leadsTo, tempEdge.cost)
                );
        }
        else //if (ed.cost == 2)
            edgesToEvaluate.push(edge(ed.distToBegin+1, ed.leadsTo, 1));
    }
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    int z;
    cin >> z;

    while (z--)
    {
        int n, m;
        cin >> n >> m;

        vector<vector<edge>> graph = vector<vector<edge>>(n+1);
        vector<int> dist(n+1,-2);
        // dist[0] = -1;

        for (int i = 0; i < m; i++)
        {
            pair<int, int> temp;
            char costId;

            cin >> temp.first >> temp.second >> costId;

            graph[temp.first].push_back(edge(-2, temp.second, 1 + (costId == '#')));
            graph[temp.second].push_back(edge(-2, temp.first, 1 + (costId == '#')));
        }

        BFS(edge(-1, 1, 1), graph, dist);

        // TUTAJ WYPIS
        for (int i = 1; i <= n; i++)
        {
            if (dist[i] == -2)
                cout << '!';
            else cout << dist[i];

            cout << '\n';
        }
            // cout << (dist[i] == -2) ? '!' : dist[i] << '\n';
    }
    


    return 0;
}