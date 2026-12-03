#include<bits/stdc++.h>

using namespace std;


struct edge
{
    int from;
    int to;
    bool visited = false;

    edge(int from, int to) : from(from), to(to) {};
};

// struct vertex
// {
//     int number;

//     vector<int> edges;
// };

void DFS(int v, vector<vector<edge*>> &graph, vector<edge*> &answer)
{
    for (edge *e : graph[v])
    {
        if (!e->visited)
        {
            answer.push_back(e);
            e->visited = true;
            DFS(e->to, graph, answer);
        }
    }
}

int main()
{
    int z;

    cin >> z;

    while (z--)
    {
        int n, m;

        cin >> n >> m;

        vector<vector<edge*>> graph(n+10);

        // for (int i = 1; i <= n; i++)
        //     graph[i] = i;

        while (m--)
        {
            int from, to;
            cin >> from >> to;



            graph[from].push_back(&edge(from, to));
            
            edge * edg = graph[from].back();
            
            graph[to].push_back(edg);
        }

        int myVertex = n+5;

        for (int i = 1; i <= n; i++)
        {
            if (graph[i].size() % 2)
            {
                graph[i].push_back(&edge(i, myVertex));

                edge * edg = graph[i].back();

                graph[myVertex].push_back(edg);
            }
        }

        vector<edge*> answer;

        DFS(1, graph, answer);

        vector<vector<edge*>> finalAnswer;

        for (const edge * edg : answer)
        {
            
        }
            
    }

    return 0;
}