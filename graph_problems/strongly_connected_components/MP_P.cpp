#include<bits/stdc++.h>

using namespace std;

struct edge
{
    const bool special;
    const bool reversed = false;
    int to;

    bool isSpecial() {return special;}

    edge(bool special, bool reversed, int to) : special(special), reversed(reversed), to(to) {};
};


struct vertex
{
    int number;
    bool reversed;

    vertex(int number, bool reversed) : number(number), reversed(reversed) {}
};

void DFSpost(vector<vector<edge>> &graph, int start, vector<pair<int, bool>> &postOrder, bool visited[][2])
{
    function<void(int, bool)> innerDfs = [&](int v, bool walkingReverse)
    {
        if (visited[v][walkingReverse])
            return;
        visited[v][walkingReverse] = true;

        for (edge & e : graph[v])
        {
            if (e.reversed != walkingReverse || visited[e.to][walkingReverse] == true)
                continue;
        
            if (e.special)
                innerDfs(e.to, !walkingReverse);
            else innerDfs(e.to, walkingReverse);
        }

        postOrder.push_back({v, walkingReverse});
    };
    
    innerDfs(start, false);
    innerDfs(start, true);
}

void sssDFS(vector<vector<edge>> &graph, pair<int, bool> start, vector<vector<pair<int, bool>>> &sssVector)
{
    function<void(pair<int, bool>)> innerDfs = [&](pair<int, bool> v)
    {
        // TODO: check the if below
        if (sssVector[v.first][v.second].first != -1)
            return;
        sssVector[v.first][v.second] = start;

        for (edge & e : graph[v.first])
        {
            // TODO: check whether this should be the only difference in DFS
            if (e.reversed == v.second)
                continue;
        
            if (e.special)
                innerDfs({e.to, !v.second});
            else innerDfs({e.to, v.second});
        }
    };

// TODO: check this
    innerDfs(start);
}

int main() {
    int z;

    while (z--)
    {
        int n, m;

        cin >> n >> m;

        vector<vector<edge>> graph(n+10);
        vector<vector<edge>> reversedGraph(n+10);

// first postorder, then sss vector
        vector<pair<int, bool>> postorder;
        vector<vector<pair<int, bool>>> sssVector;

        for (int i = 1; i <= m; i++)
        {
            int from, to, special;

            cin >> from >> to >> special;

            graph[from].push_back(edge(special == 1, false, to));
            graph[to].push_back(edge(special == 1, true, to));
        }

        bool visited[graph.size()][2] = {};
        
        for (int i = 1; i <= n; i++)
        {
            DFSpost(graph, i, postorder, visited);
        }

        sssVector.resize(graph.size(), {{-1, -1}, {-1, -1}});        

        for (int i = postorder.size()-1; i >= 0; i--)
        {
            sssDFS(graph, postorder[i], sssVector);
        }
        
        // TODO: sprawdzić czy da się wrócić tą samą stroną
        vector<vector<set<int>>> sssSizes(n+10, {set<int>(), set<int>()});
        for (auto q : postorder)
        {
            pair<int, bool> connectedPartRoot = sssVector[q.first][q.second];
            sssSizes[q.first][q.second].insert(q.first);
        }

        for (int i = 1; i <= n; i++)

        cout << '\n';
    }

    return 0;
}