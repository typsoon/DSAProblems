#include<iostream>
#include<vector>
#include<functional>

using namespace std;

struct house
{
    int childreen[2] = {0,0};
    int howManyLiveHere = 0;
    int distanceToParent = 0;
};

class solver
{
private:
    const vector<house> &tree;
    const string order;
    vector<int> distanceToRoot;
    vector<int> howManyPass;
    vector<int> howBigIsSubtree;
    int centroid;
    int smerfCount;

    void printInOrder(vector<int> &what);
    void calculateDistToRoot(int vertex);
    int calculateHowManyPass(int vertex);
    int calculateSubtree(int vertex);
    
    // returns true if the vertex is a centroid
    bool isCentroid(int vertex);
    int calculateCentroid();
public:
    void printDistsToRoot() {printInOrder(distanceToRoot);};
    void printHowManyPass() {printInOrder(howManyPass);};
    void printCentroid() {cout << centroid << '\n';};

    solver(vector<house> &tree, string order) : tree(tree), order(order) 
    {
        distanceToRoot = vector<int>(tree.size(), 0);
        howManyPass = vector<int>(tree.size(), 0);    
        howBigIsSubtree = vector<int>(tree.size(), 0);    
        calculateDistToRoot(1);
        calculateHowManyPass(1);
        
        centroid = calculateCentroid();
    }
};

void solver::printInOrder(vector<int> &what)
{
    function<void(int)> DFS = [&](int vertex)
    {
        if(vertex == 0)
            return;

        // Preorder
        if(order[1] == 'R')
            cout << what[vertex] << ' ';
            
        DFS(tree[vertex].childreen[0]);

//      Inorder
        if(order[1] == 'N')
            cout << what[vertex] << ' ';
        
        DFS(tree[vertex].childreen[1]);

        // Postorder
        if(order[1] == 'O')
            cout << what[vertex] << ' ';
    };

    DFS(1);
    cout << '\n';
}

void solver::calculateDistToRoot(int vertex)
{   
    distanceToRoot[vertex] += tree[vertex].distanceToParent;
    
    for(int child: tree[vertex].childreen)
    {
        if(child == 0)
            continue;
        
        distanceToRoot[child] += distanceToRoot[vertex];
        calculateDistToRoot(child);
    }
}

int solver::calculateHowManyPass(int vertex)
{
    for(int child : tree[vertex].childreen)
    {
        if(child == 0)
            continue;

        howManyPass[vertex] += calculateHowManyPass(child);
    }

    return howManyPass[vertex] + tree[vertex].howManyLiveHere;
}

bool solver::isCentroid(int vertex)
{
    return (vertex != 0)
    && (howBigIsSubtree[tree[vertex].childreen[0]] <= smerfCount/2)
    && (howBigIsSubtree[tree[vertex].childreen[1]] <= smerfCount/2)
    && (smerfCount+1)/2 <= howManyPass[vertex]+tree[vertex].howManyLiveHere;
}

// It returns the size of subtree
int solver::calculateSubtree(int vertex)
{
    howBigIsSubtree[vertex] = tree[vertex].howManyLiveHere;

    for(auto child : tree[vertex].childreen)
    {
        if(child == 0)
            continue;

        howBigIsSubtree[vertex] += calculateSubtree(child);
    }

    return howBigIsSubtree[vertex];
}

int solver::calculateCentroid()
{
    smerfCount = howManyPass[1]+tree[1].howManyLiveHere;
    calculateSubtree(1);

// returns 0 if there is no centroid in currently evaluated segment
    function<int(int)> DFS = [&](int vertex) -> int
    {
        if(vertex == 0)
            return 0;

        // Preorder
        if(order[1] == 'R')
            if(isCentroid(vertex) == true)
                return vertex;

        {
            int temp = DFS(tree[vertex].childreen[0]);
            if(temp != 0)
                return temp;
        }    

//      Inorder
        if(order[1] == 'N')
            if(isCentroid(vertex) == true)
                return vertex;

        {
            int temp = DFS(tree[vertex].childreen[1]);
            if(temp != 0)
                return temp;
        }    

        // Postorder
        if(order[1] == 'O')
            if(isCentroid(vertex) == true)
                return vertex;

        return 0;
    };

    return DFS(1);
}

int main()
{
    int z;

    cin >> z;

    while (z--)
    {
        int n;

        cin >> n;
        vector<house> tree(n+1);
        string order;

        for (int i = 1; i <= n; i++)
        {
            cin >> tree[i].childreen[0];
            cin >> tree[i].childreen[1];
            cin >> tree[i].howManyLiveHere;
            cin >> tree[i].distanceToParent;
        }
        cin >> order;
        
        solver S(tree, order);
        S.printDistsToRoot();
        S.printHowManyPass();
        S.printCentroid();
    }
    

    return 0;
}