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


void DFS(int v, vector<queue<edge *>> &graph, queue<int> &answer)
{
    function<void(int)> myDfs = [&](int v)
    {
        while (!graph[v].empty())
        {
            edge * e = graph[v].front();
            graph[v].pop();

            if (!e->visited)
            {
                e->visited = true;
                myDfs(e->getOtherEnd(v));
            }
            else delete e;
        }

        answer.push(v);
    };

    myDfs(v);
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

        vector<queue<edge *>> graph(n + 10);

        while (m--)
        {
            int from, to;
            cin >> from >> to;

            edge * edg = new edge(from, to);

            graph[from].push(edg);
            graph[to].push(edg);

        }

        int myVertex = n + 5;


        for (int i = 1; i <= n; i++)
        {
            if (graph[i].size() % 2)
            {
                edge * edg = new edge(i, myVertex);
                
                graph[i].push(edg);
                graph[myVertex].push(edg);

            }
        }

        queue<int> answer;
 
        if (!graph[myVertex].empty())
            DFS(myVertex, graph, answer);
        else DFS(1, graph, answer);
 
        vector<vector<int>> finalAnswer(1);
 
        int answerSize = answer.size()-1;
        int i = 0;
        while (!answer.empty())
        {
            if(answer.front() == myVertex)
            {
                if(i && i != answerSize)
                    finalAnswer.push_back(vector<int>());
            }
            else finalAnswer.back().push_back(answer.front());

            answer.pop();
            i++;
        }
 
        cout << finalAnswer.size() << '\n';
 
        for (const vector<int> &vec : finalAnswer)
        {
            cout << vec.size() << ' ';
            for (int printed : vec)
            {
                cout << printed << ' ';
            }
            cout << '\n';
        }

    }   

    return 0;
}