#include<bits/stdc++.h>

using namespace std;

struct node
{
    static const int NOTSET = -10;

    // TODO : check if obsolete
    int number;

    vector<node*> paths;

    int distFromDanger = NOTSET;
    int bestPath = NOTSET;
    int bfsDist = NOTSET;

    bool canOmit = true;
};

node dangerNeighbour;

void BFSdangerDist(node &start, int n, vector<node> &nodeSet)
{
    for (node &myNd : nodeSet)
        myNd.bfsDist = myNd.NOTSET;

    queue<node*> toEval;
    start.bfsDist = 0;
    toEval.push(&start);

    while (!toEval.empty())
    {
        node * nd = toEval.front();
        toEval.pop();
    
    // Handled
        nd->distFromDanger = nd->bfsDist-1;

        for (node * child : nd->paths)
        {
            if (child->bfsDist == child->NOTSET)
            {
                child->bfsDist = nd->bfsDist+1;
                toEval.push(child);
            }
        }
    }
}

void BFSexists(node &start, node &end, vector<node> &nodeSet)
{
    for (node &myNd : nodeSet)
        myNd.bfsDist = myNd.NOTSET;

    queue<node*> toEval;
    end.bfsDist = 0;
    end.bestPath = end.distFromDanger;
    toEval.push(&end);

    while (!toEval.empty())
    {
        node * nd = toEval.front();
        toEval.pop();

        for (node * child : nd->paths)
        {
            if (child->distFromDanger == 0)
                continue;

            if (child->bfsDist == child->NOTSET)
            {
                child->bfsDist = nd->bfsDist+1;
                toEval.push(child);

                child->bestPath = min(child->distFromDanger, nd->bestPath);
                continue;
            }

            if (child->bfsDist == nd->bfsDist+1)
                child->bestPath = max(child->bestPath, nd->bestPath);
        }
    }
}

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

void BFSdoesntExist(node &start, node &end, vector<node> &nodeSet)
{
    for (node &myNd : nodeSet)
        myNd.bfsDist = myNd.NOTSET;

    queue<node*> toEval;
    end.bfsDist = 0;
    end.bestPath = end.distFromDanger;
    toEval.push(&end);

    while (!toEval.empty())
    {
        node * nd = toEval.front();
        toEval.pop();

        for (node * child : nd->paths)
        {
            if (nd->canOmit == false && child->distFromDanger == 0)
                continue;

            if (child->bfsDist == child->NOTSET)
            {
                child->bfsDist = nd->bfsDist+1;
                toEval.push(child);

                child->canOmit = min(child->canOmit, nd->canOmit);
                
                continue;
            }

            if (child->bfsDist == nd->bfsDist+1)
                child->canOmit = max(child->canOmit, nd->canOmit);
        }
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
        
        int x, y;
        cin >> x >> y;

        int k;
        cin >> k;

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

        BFSdangerDist(dangerNeighbour, n, nodeSet);

        node &start = nodeSet[x], &end = nodeSet[y];
        BFSexists(start, end, nodeSet);

        if (start.bfsDist != start.NOTSET)
        {
            cout << "TAK " << start.bestPath << '\n';
            cout << start.bfsDist+1 << ' ';
            printPath(start, end, nodeSet);
        }
        else
        {
            BFSdoesntExist(start, end, nodeSet);
            
            if (start.bfsDist != start.NOTSET)
            {
                cout << "TAK " << 0 << '\n';
                cout << start.bfsDist+1 << ' ';
                printPath(start, end, nodeSet);
            }
            else cout << "NIE\n";            
        }
    }
    

    return 0;
}