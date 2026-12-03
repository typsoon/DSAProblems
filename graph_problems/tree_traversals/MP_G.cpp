#include<bits/stdc++.h>

using namespace std;

class solver
{
    private:
        int root;
        vector<pair<int, int>> tree;

    public:
        void solveAndPrintAnswer();

        solver(size_t n, int r) : root(r), tree(vector<pair<int,int>>(n+1)) 
        {
            for (size_t i = 1; i <= n; i++)
                cin >> tree[i].first >> tree[i].second;
        }
};

void solver::solveAndPrintAnswer()
{
    int head = -1;
    int act = root, parent = head;
    
    cout << act << ' ';

    while (act != head)
    {
        if(act == 0)
        {
            act = parent;
            parent = 0;
        }
        else
        {
            int tmp = tree[act].first;
            tree[act].first = tree[act].second;
            tree[act].second = parent;
            parent = act;
            act = tmp;

            if(act > 0)
                cout << act << ' ';
        }
    }
}


int main()
{
    int z;
    cin >> z;

    while (z--)
    {
        int n, r;

        cin >> n >> r;

        solver S(n, r);
        S.solveAndPrintAnswer();
        cout << '\n';
    }
    
    return 0;
}