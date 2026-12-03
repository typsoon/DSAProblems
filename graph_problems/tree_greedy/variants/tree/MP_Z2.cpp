#include<bits/stdc++.h>

using namespace std;

vector<int> parent;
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
            parent[temp] = i;
        }
    }

    while (k--)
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
        degree[evaluated]--;

        if (dangerous[evaluated] && exitAccess[evaluated])// && !stollen[evaluated])
            sec(evaluated);

        if (evaluated == 0)
            continue;

        if (stollen[evaluated] || dangerous[evaluated])
            dangerous[parent[evaluated]] = true;
        else if (exitAccess[evaluated])
        {
            if (stollen[parent[evaluated]])
                sec(evaluated);
            else exitAccess[parent[evaluated]] = true;
        }

        degree[parent[evaluated]]--;
        if (degree[parent[evaluated]] == 1)
            toEvaluate.push(parent[evaluated]);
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

        // queue<int> toEvaluate;
        // parent = vector<int>(n,0);
        // dangerous = vector<bool>(n, 0);
        // exitAccess = vector<bool>(n, 0);
        // stollen = vector<bool>(n, 0);
        // degree = vector<int>(n, 0);
        
        parent.clear();
        dangerous.clear();
        exitAccess.clear();
        stollen.clear();
        degree.clear();

        queue<int> toEvaluate;
        parent.resize(n, 0);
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