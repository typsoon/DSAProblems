#include<bits/stdc++.h>

using namespace std;

struct edge
{
    const bool special;
    const bool reversed;
    int to;

    bool isSpecial() {return special;}

    edge(bool special, bool reversed, int to) : special(special), reversed(reversed), to(to) {};
};


struct vertex
{
    int number = -1;
    bool reversed = 0;

    bool empty() {return number == -1;}
    vertex(int number = -1, bool reversed = 0) : number(number), reversed(reversed) {}
};

void DFSpost(vector<vector<edge>> &graph, int start, vector<vertex> &postOrder, bool visited[][2])
{
    function<void(vertex)> innerDfs = [&](vertex v)
    {
        if (visited[v.number][v.reversed])
            return;
        visited[v.number][v.reversed] = true;

        for (edge & e : graph[v.number])
        {
            if (e.reversed != v.reversed)
                continue;
        
            bool orientationAfterStep = e.isSpecial() ? !v.reversed : v.reversed;

            innerDfs(vertex(e.to, orientationAfterStep));
        }

        postOrder.push_back(v);
    };
    
    innerDfs(vertex(start, true));
    innerDfs(vertex(start, false));
}

void sssDFS(vector<vector<edge>> &graph, vertex start, vector<vector<vertex>> &sssVector)
{
    function<void(vertex)> innerDfs = [&](vertex v)
    {
        // TODO: check the if below
        if (!sssVector[v.number][v.reversed].empty())
            return;
        sssVector[v.number][v.reversed] = start;

        for (edge & e : graph[v.number])
        {
            // TODO: check whether this should be the only difference in DFS
            bool orientationAfterStep = e.isSpecial() ? !v.reversed : v.reversed;
            
            
            if (e.reversed != orientationAfterStep)
                continue;

            // sssVector[e.to][v.reversed] = start;

            innerDfs(vertex(e.to, orientationAfterStep));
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

        vector<vector<edge>> graph(n+10);
        // vector<vector<edge>> reversedGraph(n+10);

// first postorder, then sss vector
        vector<vertex> postorder;
        vector<vector<vertex>> sssVector;

        for (int i = 1; i <= m; i++)
        {
            int from, to, special;

            cin >> from >> to >> special;

            graph[from].push_back(edge(special == 1, false, to));
            graph[to].push_back(edge(special == 1, true, from));
        }

        bool visited[graph.size()][2] = {};

        for (int i = 1; i <= n; i++)
        {
            DFSpost(graph, i, postorder, visited);
        }

        sssVector.resize(graph.size(), vector<vertex>(2));     

        for (int i = postorder.size()-1; i >= 0; i--)
        {
            sssDFS(graph, postorder[i], sssVector);
        }
        
        // TODO: sprawdzić czy da się wrócić tą samą stroną
        vector<vector<set<int>>> sssSizes(n+10, {set<int>(), set<int>()});
        for (vertex & q : postorder)
        {
            // sprawdzanie czy da się wrócić tą samą stroną
            const vertex &connectedPartRoot = sssVector[q.number][q.reversed];
            sssSizes[connectedPartRoot.number][connectedPartRoot.reversed].insert(q.number);
        }

        for (int i = 1; i <= n; i++) 
        {
            const vertex &connectedPartRoot = sssVector[i][1];
 
            cout << sssSizes[connectedPartRoot.number][connectedPartRoot.reversed].size()-1 << ' ';
        }

        cout << '\n';
    }

    return 0;
}