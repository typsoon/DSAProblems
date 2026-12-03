#include<bits/stdc++.h>

using namespace std;

struct edge 
{
    int to;
    long long length;

    edge(int to, long long length) : to(to), length(length) {}
};

void DFS(vector<vector<edge>> &graph, bool visited[], vector<long long> &timesDest, vector<long long> &timesStart, int t, int vertex, long long length)
{
    if (visited[vertex])
        return;
    visited[vertex] = true;

    if (vertex > 0 && vertex <= 2*t)
    {
        if (vertex <= t)
            timesStart.push_back(length);
        else timesDest.push_back(length);
    }
    
    for (const edge& e : graph[vertex])
    {
        if (!visited[e.to])
            DFS(graph, visited, timesDest, timesStart, t, e.to, length + e.length);
    }
}

// vector<long long>&& CustomCountSort(const vector<long long> &data, const long long n, const int phaseNumber)
vector<long long> CustomCountSort(const vector<long long> &data, const long long n, const int phaseNumber)
{
    auto getKey = [phaseNumber, n](long long num)
    {
        for (int i = 1; i < phaseNumber; i++)
            num /= n;

        return num % n;
    };
    
    vector<long long> upperBases(n, 0);

    vector<long long> answer(data.size());

    for (long long num : data)
        upperBases[getKey(num)]++;

   for (int i = 1; i < n; i++)
        upperBases[i] += upperBases[i-1];
    
    // TODO: dopasować to do treści zadania (chodzi mi o duplikaty) możliwe, że trzeba to będzie zrobić dalej
    
    for (int i = data.size()-1; i >= 0; i--)
    {
        long long key = getKey(data[i]);
        answer[--upperBases[key]] = data[i];
    }

    // return move(answer);
    return answer;
}

void CustomRadixSort(vector<long long> &data, const long long n)
{
    for (int phase = 1; phase <= 3; phase++)
        data = CustomCountSort(data, n, phase);
}

long long calculateAnswer(vector<long long> &timesStart, const vector<long long> &timesDest)
{
    long long answer = timesStart.front() + timesDest.back();

    for (int i = 1; i < timesStart.size();i++)
    {
        if (timesStart[i] <= timesStart[i-1])
            timesStart[i] = timesStart[i-1]+1;
        
        answer = max(answer, timesStart[i] + timesDest[timesDest.size()-1-i]);
    }
    
    return answer + 1;
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    int z;

    cin >> z;

    while (z--)
    {
        int t, n;

        cin >> t >> n;

        vector<vector<edge>> graph(n);

// n-1 lines 
        for(int i = 1; i < n;i++)
        {
            int a, b;
            long long c;

            cin >> a >> b >> c;

            graph[a].emplace_back(b, c);
            graph[b].emplace_back(a, c);
        }

        bool visited[n]{};

        vector<long long> timesDest, timesStart;

        DFS(graph, visited, timesDest, timesStart, t, 0, 0);

        CustomRadixSort(timesStart, n);
        CustomRadixSort(timesDest, n);
    
        for (auto i : timesStart)
            cout << i << ' ';
        cout << '\n';

        for (auto i : timesDest)
            cout << i << ' ';
        cout << '\n';

        cout << calculateAnswer(timesStart, timesDest) << '\n';
    }
    
    return 0;
}