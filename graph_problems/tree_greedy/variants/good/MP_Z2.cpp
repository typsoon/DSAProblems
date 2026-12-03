#include<bits/stdc++.h>

using namespace std;

vector<vector<int>> tree;
vector<bool> dangerous;
vector<bool> exitAccess;
vector<bool> stollen;
vector<int> degree;

void inputAndPreprocess(int n, int k, queue<int> &toEvaluate)
{
    for (int i = 0; i < n; i++)
    {
        int num;
        cin >> num;
        if (num == 0)
        {
            toEvaluate.push(i);
            exitAccess[i] = true; 
        }
        degree[i] += num;

        while (num--)
        {
            int temp;
            cin >> temp;
            
            degree[temp]++;
            
            tree[i].push_back(temp);
            tree[temp].push_back(i);
        }
    }

    for (int i = 0; i < k; i++)
    {
        int temp;
        cin >> temp;
        if (exitAccess[temp])
        {
            while (k--)
                cin >> temp;

            throw (string) "IMPOSSIBLE";
        }
        
        stollen[temp] = true;
    }
}

vector<int> solve(queue<int> &toEvaluate)
{
    vector<int> answer;
    auto sec = [&](int what)
    {
        answer.push_back(what);
        dangerous[what] = false;
        exitAccess[what] = false;
    };

    while (!toEvaluate.empty())
    {
        int evaluated = toEvaluate.front();
        toEvaluate.pop();

        ///TODO: check this
        if (dangerous[evaluated] && exitAccess[evaluated])// && !stollen[evaluated])
            sec(evaluated);

        if (stollen[evaluated] || dangerous[evaluated])
        {
            for (int q : tree[evaluated])
                dangerous[q] = true;
        }
        if (exitAccess[evaluated])
        {
            for (int q : tree[evaluated])
            {
                if (degree[q] == 0)
                    continue;

                if (stollen[q])
                    sec(evaluated);
                else exitAccess[q] = true;
            }
        }

        for (int q : tree[evaluated])
        {
            if (degree[q])
            {
                degree[q]--;
                if (degree[q] == 1)
                    toEvaluate.push(q);
            }
        }

        degree[evaluated]--;
    }

    return answer;
}

void output(const vector<int> &answer)
{
    cout << answer.size() << ' ';
    for (int q : answer)
        cout << q << ' ';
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
        int n, k;
        cin >> n >> k;

// vector<int> answer; 
// queue<int> toEvaluate;
// vector<vector<int>> tree;
// vector<bool> dangerous;
// vector<bool> exitAccess;
// vector<bool> secured;
// vector<bool> stollen;
// vector<int> degree;
        // queue<int> toEvaluate;
        // tree = vector<vector<int>>(n);
        // dangerous = vector<bool>(n, 0);
        // exitAccess = vector<bool>(n, 0);
        // stollen = vector<bool>(n, 0);
        // degree = vector<int>(n, 0);
        // secured = vector<bool>(n, 0);

        tree.clear();
        dangerous.clear();
        exitAccess.clear();
        stollen.clear();
        degree.clear();

        queue<int> toEvaluate;
        tree.resize(n);
        dangerous.resize(n, false);
        exitAccess.resize(n, false);
        stollen.resize(n, false);
        degree.resize(n, 0);

        try
        {
            inputAndPreprocess(n, k, toEvaluate);
        }
        catch(string message)
        {
            cout << message << '\n';
            continue;
        }

        vector<int> answer = solve(toEvaluate);
        output(answer);
    }

    return 0;
}