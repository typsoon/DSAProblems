#include<bits/stdc++.h>

using namespace std;

struct edge 
{
    const int from, to;

    int lineNumber = -1;

    bool wasVisited = false;

    int getOtherEnd(const int v)
    {
        if (v == from) return to;
        else if (v == to) return from;
        else throw "ERROR";
    }

    void visit(int lineNumber) 
    {
        wasVisited = true;
        this->lineNumber = lineNumber;    
    }

    bool isAssignedToLine() {return !(lineNumber == -1);}

    edge(int from, int to) : from(from), to(to) {}; 
};

struct vertex
{
    int number;

    vector<edge> edges;
    int firstEvaluated;

    int firstReachedByLine = -1;

    int howManyEvaluated = 0;

    bool evaluated(){return firstEvaluated == 0;}

    void addEdge(edge e) 
    {
        edges.push_back(e);
        firstEvaluated = edges.size();
    }
};

struct busLine
{
    vector<edge*> roads;

    bool isFinished;
};

void solve(vector<vertex> &graph, vector<busLine> &answer, int n)
{
    queue<vertex*> toEvaluate;

    for (int i = 1; i <= n; i++)
    {
        if (graph[i].edges.size() == 1)
            toEvaluate.push(&graph[i]);
    }

    // function<int(vertex*)> getBusLineNumber = [&](vertex * v) -> int
    // {
        
    // };

    edge * actEdge = nullptr;

    while (!toEvaluate.empty())
    {
        vertex * act = toEvaluate.front();
        // vertex has one not evaluated edge
        toEvaluate.pop();
        
        if (act->firstReachedByLine == -1)
        {
            answer.push_back(busLine());

            act->firstReachedByLine = answer.size()-1;
        }

        int i = 0;
        while (act->edges[i].wasVisited) {i++;}
        actEdge = &act->edges[i];

        vertex * to = &graph[actEdge->getOtherEnd(act->number)];

        to->howManyEvaluated--;

        if (!to->howManyEvaluated)
        {
            answer[to->firstReachedByLine].roads.push_back(actEdge);

            toEvaluate.push(to);
            to->firstReachedByLine = act->firstReachedByLine;

            actEdge->visit(act->firstReachedByLine);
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

        vector<vertex> graph(n+10);
        vector<busLine> answer;

        for (int i = 1; i <= n; i++)
            graph[i].number = i;

        while (m--)
        {
            int from, to;
            cin >> from >> to;

            edge e(from, to);
            graph[from].addEdge(e);
            graph[to].addEdge(e);
        }
        
    }

    return 0;
}