#include<bits/stdc++.h>

using namespace std;

class solver
{
private:
    struct node
    {
        int leftChild;
        int rightSibl;
        int subTreeSize = 1;
        
        // obsolete
        int distToparent;
    };
    int size;
    vector<node> tree;

    vector<int> answer;

    void calcSubTree(int vertex)
    {
        if (vertex == -1)
            return;


        // potencially
        bool canBeCentro = true;
        int child = tree[vertex].leftChild;
        while (child != -1)
        // for (int child = tree[vertex].leftChild; child != -1; child = tree[child].rightSibl)
        {
            calcSubTree(child);

            if (tree[child].subTreeSize > size/2)
                canBeCentro = false;

            tree[vertex].subTreeSize += tree[child].subTreeSize;

            child = tree[child].rightSibl;
        }

        if (canBeCentro && size - tree[vertex].subTreeSize <= size/2)
            answer.push_back(vertex);        
    }
public:
    vector<int> getAnswer() {return answer;};

    solver(int n) : size(n), tree(vector<node>(n))
    {
        for (int i = 0; i < n; i++)
            cin >> tree[i].leftChild >> tree[i].rightSibl >> tree[i].distToparent;

        if (size > 1)
            calcSubTree(0);
        else answer.push_back(0);
    }
};

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    int z;

    cin >> z;

    while (z--)
    {
        int n;
        cin >> n;

        solver S(n);
        vector<int> ans = S.getAnswer();
        sort(ans.begin(), ans.end());

        for (int q : ans)
            cout<< q << " ";
        cout << '\n';
    }
    
    return 0;
}


//     void calcSubTree(int vertex, int parent)
//     {
//         if (vertex == -1)
//             return;

//         calcSubTree(tree[vertex].leftChild, vertex);
//         tree[parent].subTreeSize += tree[vertex].subTreeSize;

//         if (tree[vertex].rightSibl != -1)
//             calcSubTree(tree[vertex].rightSibl, parent);

// // Is centroid?
//         if (tree[vertex].subTreeSize == size/2)
//         {
//             answer.push_back(parent);

//             if (size % 2 == 0)
//                 answer.push_back(vertex);
//         }
//         else if (tree[vertex].subTreeSize == size/2 -1 
//         && tree[parent].subTreeSize > size/2)
//             answer.push_back(parent);
// // 
//     }