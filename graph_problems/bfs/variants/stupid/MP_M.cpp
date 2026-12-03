#include<iostream>
#include<functional>
#include<queue>

using namespace std;

constexpr int maxn = 1e6+10;

struct node
{
    static const int NOTSET = -10;

    int number;

    vector<node*> paths;

    int distFromDanger = NOTSET;
    int bestPath = NOTSET;
    int bfsDist = NOTSET;
    int canOmit = true;

    bool bfsUnvisited() {return bfsDist == NOTSET;}
    bool dangerous() {return distFromDanger == 0;}

    void clear() 
    {
        paths.clear();

        distFromDanger = NOTSET;
        bestPath = NOTSET;
        bfsDist = NOTSET;
        canOmit = true;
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
        to->bestPath = min(to->distFromDanger, from->bestPath);
        return true;
    }

    if (to->bfsDist == from->bfsDist+1)
        to->bestPath = max(to->bestPath, from->bestPath);

    return false;
};

auto calcDoesntExist = [](node * from, node * to) -> bool
{
    if (from->canOmit == false && to->dangerous())
        return false;
    
    if (to->bfsUnvisited())
    {
        if (!from->canOmit)
            to->canOmit = false;
        
        return true;
    }
    
    if (to->bfsDist == from->bfsDist+1)
        to->canOmit = to->canOmit || from->canOmit;
    
    return false;
};


void printPath(node &start, node &end, vector<node> &nodeSet)
{
    cout << start.number << ' ';
    
    node * act = &start;

    while (act != &end)
    {
        for (node * child : act->paths)
        {
            if (child->bfsDist == act->bfsDist-1)
            {
                act = child;
                break;
            }
        }

        cout << act->number << ' ';
    }

    cout << '\n';
}

node dangerNeighbour;
vector<node> nodeSet(maxn);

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
        
        for (int i = 1; i <= n; i++)
        {
            nodeSet[i].clear();
            nodeSet[i].number = i;
        }
        dangerNeighbour.clear();

        int x, y;
        cin >> x >> y;

        int k;
        cin >> k;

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

        end.bestPath = end.distFromDanger;
        BFS(end, nodeSet, calcExists);

        if (start.bfsDist != start.NOTSET)
        {
            cout << "TAK " << start.bestPath << '\n' << start.bfsDist+1 << ' ';
            printPath(start, end, nodeSet);
        }
        else
        {
            BFS(end, nodeSet, calcDoesntExist);
            
            if (start.bfsDist != start.NOTSET)
            {
                cout << "TAK " << 0 << '\n' << start.bfsDist+1 << ' ';
                printPath(start, end, nodeSet);
            }
            else cout << "NIE\n";            
        }
    }

    return 0;
}