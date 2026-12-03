#include<iostream>
#include<functional>
#include<queue>

using namespace std;

struct node
{
    static const int NOTSET = -10;

    int number;

    vector<node*> paths;
    node * bPrev = nullptr;

    int distFromDanger = NOTSET;
    int bestPath = NOTSET;
    int bfsDist = NOTSET;

    bool bfsUnvisited() {return bfsDist == NOTSET;}
    bool dangerous() {return distFromDanger == 0;}

    bool canOmit = true;

    void clear()
    {
        paths.clear();

        // distFromDanger = NOTSET;
        // bestPath = NOTSET;
        // bfsDist = NOTSET;
        // canOmit = true;
    }

    ~node() {clear();}
};

void BFS(node &start, vector<node> &nodeSet, function<bool(node*, node*)> processEdge)
{
    for (node &nd : nodeSet)
        nd.bfsDist = nd.NOTSET;

    queue<node*> toEval;
    start.bfsDist = 0;
    toEval.push(&start);

    while (!toEval.empty())
    {
        node * nd = toEval.front();
        toEval.pop();

        for (node * child : nd->paths)
        {
            if (processEdge(nd, child))
            {
                child->bfsDist = nd->bfsDist+1;
                toEval.push(child);
            }
        }
    }
}

auto calcDangerDist = [](node * from, node * to) -> bool
{
    from->distFromDanger = from->bfsDist-1;

    return to->bfsUnvisited();
};

auto calcExists = [](node * from, node * to) -> bool
{
    if (to->dangerous())
        return false;
    
    if (to->bfsUnvisited())
    {
        to->bPrev = from;
        to->bestPath = min(to->distFromDanger, from->bestPath);
        return true;
    }

    if (to->bfsDist == from->bfsDist+1)
    {
        if (from->bestPath > to->bestPath)
        {
            to->bestPath = min(to->distFromDanger, from->bestPath);
            to->bPrev = from;
        }
    }

    return false;
};

auto calcDoesntExist = [](node * from, node * to) -> bool
{
    if (from->canOmit == false && to->dangerous())
        return false;
    
    if (to->bfsUnvisited())
    {
        to->bPrev = from;
        if (!from->canOmit)
            to->canOmit = false;
        
        return true;
    }
    
    if (to->bfsDist == from->bfsDist+1)
    {
        if (from->canOmit)
        {
            to->canOmit = true;
            to->bPrev = from;
        }
    }
    
    return false;
};

void printPath(node &start)
{
    node * act = &start;

    while (act != nullptr)
    {
        // if (act->bestPath < start.bestPath)
        //     throw "EKKEE";

        cout << act->number << ' ';
        act = act->bPrev;
    }
    
    cout << '\n';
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
        
        int x, y;
        cin >> x >> y;

        int k;
        cin >> k;

        node dangerNeighbour;
        vector<node> nodeSet(n+1);

        for (int i = 1; i <= n; i++)
            nodeSet[i].number = i;

        for (int i = 0; i < k; i++)
        {
            int dangerous;
            cin >> dangerous;

            nodeSet[dangerous].distFromDanger = 0;
            dangerNeighbour.paths.push_back(&nodeSet[dangerous]);
            nodeSet[dangerous].canOmit = false;
        }
        
        for (int i = 0; i < m; i++)
        {
            int a, b;
            cin >> a >> b;

            nodeSet[a].paths.push_back(&nodeSet[b]);
            nodeSet[b].paths.push_back(&nodeSet[a]);
        }

        node &start = nodeSet[x], &end = nodeSet[y];
        BFS(dangerNeighbour, nodeSet, calcDangerDist);

        start.bestPath = start.distFromDanger;
        BFS(start, nodeSet, calcExists);

        if (start.bfsDist != start.NOTSET)
        {
            cout << "TAK " << start.bestPath << '\n' << start.bfsDist+1 << ' ';
            printPath(start);
        }
        else
        {
            BFS(start, nodeSet, calcDoesntExist);
            
            if (start.bfsDist != start.NOTSET)
            {
                cout << "TAK " << 0 << '\n' << start.bfsDist+1 << ' ';
                printPath(start);
            }
            else cout << "NIE\n";            
        }

        for (node &nd : nodeSet)
            nd.paths.clear();
        dangerNeighbour.clear();
    }

    return 0;
}