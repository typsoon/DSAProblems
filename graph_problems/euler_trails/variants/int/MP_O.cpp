#include <bits/stdc++.h>

using namespace std;

struct edge
{
    const int from;
    const int to;
    bool visited = false;

    int getOtherEnd(const int first) //{ return (first == from) ? to : from;}
    {
        if (first == from)
        {
            return to;
        }
        else if (first == to)
        {
            return from;
        }
        
        throw "ERROR";
    }

    edge(int from, int to) : from(from), to(to) {};
};

// struct vertex
// {
//     int number;

//     vector<int> edges;
// };

void DFS(int v, vector<vector<edge *>> &graph, vector<int> &answer)
{
    // for (int i = 0; i < graph[v].size();i++)
    for (int i = graph[v].size()-1; i >= 0;i--)
    {
        edge * e = graph[v][i];
        graph[v].pop_back();

        if (!e->visited)
        {
            e->visited = true;
            DFS(e->getOtherEnd(v), graph, answer);
        }
    }

    answer.push_back(v);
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

        vector<vector<edge *>> graph(n + 10);

        // for (int i = 1; i <= n; i++)
        //     graph[i] = i;
        vector<edge*> allEdges;

        while (m--)
        {
            int from, to;
            cin >> from >> to;

            edge * edg = new edge(from, to);

            graph[from].push_back(edg);
            graph[to].push_back(edg);

            allEdges.push_back(edg);
        }

        int myVertex = n + 5;


        for (int i = 1; i <= n; i++)
        {
            if (graph[i].size() % 2)
            {
                edge * edg = new edge(i, myVertex);
                
                graph[i].push_back(edg);
                graph[myVertex].push_back(edg);

                allEdges.push_back(edg);
            }
        }

        vector<int> answer;

        if (!graph[myVertex].empty())
            DFS(myVertex, graph, answer);
        else DFS(1, graph, answer);

        int size = 0;

        vector<int> finalAnswers(1);

        for (int i = 0; i < answer.size();i++)
        {
            if (answer[i] == myVertex && i != 0 && i != answer.size()-1)
                finalAnswers.push_back(0);
            else finalAnswers.back()++;
        }

        cout << size << '\n';

        int wsk = 0;
        for (int i = 0; i < answer.size();i++)
        {
            
        }

        for (edge * edg : allEdges)
            delete edg;
    }   

    return 0;
}