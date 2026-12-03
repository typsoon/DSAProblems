#include<bits/stdc++.h>

using namespace std;

void DFSpost(vector<vector<int>> &graph, int start, vector<int> &postOrder, bool visited[])
{
    function<void(int)> innerDfs = [&](int v)
    {
        if (visited[v])
            return;
        visited[v] = true;

        for (int e : graph[v])
        {
            innerDfs(e);
        }

        postOrder.push_back(v);
    };

    innerDfs(start);   
}

void sssDFS(vector<vector<int>> &revGraph, int start, vector<int> &sssVector)
{
    function<void(int)> innerDfs = [&](int v)
    {
        // TODO: check the if below
        if (sssVector[v] != -1)
            return;
        sssVector[v] = start;

        for (int e : revGraph[v])
        {
            innerDfs(e);
        }
    };

// TODO: check this
    innerDfs(start);
}

int main() {
    int z;

    cin >> z;

    while (z--)
    {
        int n, m;

        cin >> n >> m;

        vector<vector<int>> graph(2*n+10);
        vector<vector<int>> reversed(graph.size());
        // vector<vector<edge>> reversedGraph(n+10);

// first postorder, then sss vector
        vector<int> postorder;
        vector<int> sssVector(graph.size(), -1);

        for (int i = 1; i <= m; i++)
        {
            int from, to, special;

            cin >> from >> to >> special;

            graph[from].push_back(to + special*n);
            graph[n+to].push_back(n+from - special*n);

            reversed[to + special*n].push_back(from);
            reversed[n+from - special*n].push_back(n + to);
        }

        bool visited[graph.size()] = {};

        for (int i = 1; i <= 2*n; i++)
        {
            DFSpost(graph, i, postorder, visited);
        }

        for (int i = postorder.size()-1; i >= 0; i--)
        {
            sssDFS(reversed, postorder[i], sssVector);
        }
        
        // TODO: sprawdzić czy da się wrócić tą samą stroną
        
        vector<int> sssSizes(graph.size(), 0);
        for (int i = 1; i <= n; i++)
        {
            int connectedPart = sssVector[i];
            // sprawdzanie czy da się wrócić tą samą stroną
            sssSizes[connectedPart]++;
        }

        for (int i = n+1; i <= 2*n; i++)
        {
            int connectedPart = sssVector[i];
            // sprawdzanie czy da się wrócić tą samą stroną
            sssSizes[connectedPart] += (connectedPart != sssVector[i-n]);
        }
        

        for (int i = n+1; i <= 2*n; i++) 
        {
            cout << sssSizes[sssVector[i]]-1 << ' ';
        }

        cout << '\n';
    }

    return 0;
}