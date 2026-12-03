#include<iostream>
#include<vector>

#define task pair<long long, long long>

using namespace std;

bool operator < (task p1, task p2)
{
    return p1.second < p2.second || (p1.second == p2.second && p1.first < p2.first);
}

bool operator > (task p1, task p2)
{
    return !(p1 < p2) && p1 != p2;
}


int partition(vector<task> &table, int left, int right, const task &pivot)
{
    while (left <= right)
    {
        while (table[left] < pivot)
            left++;

        // while (!(table[right] < pivot))
        while (table[right] > pivot)
            right--;
           
        if (left <= right)
        {
            swap(table[left], table[right]);
            left++;
            right--;
        }
    }

    return left;
}

void quickSort(vector<task> &table, int first, int last)
{
    if (first >= last)
        return;
    
    // TODO: work on this line
    // int pivotPos = (first+last+1)/2;
    int pivotPos = first + (last - first)/2;
    task pivotEl = table[pivotPos];

    pivotPos = partition(table, first, last, pivotEl);

    quickSort(table, first, pivotPos-1);
    quickSort(table, pivotPos, last);
}


int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    unsigned int z;
    cin >> z;

    while (z--)
    {
        int n;

        cin >> n;

        vector<task> tasks(n);

        for (int i = 0; i < n; i++)
            cin >> tasks[i].first >> tasks[i].second;
        
        quickSort(tasks, 0, n-1);
        
        long long whenDoesHeStart = tasks.back().second;
        long long breakDuration = 0;

        for (int i = tasks.size()-1; i >= 0; i--)
        {
            if (tasks[i].second < whenDoesHeStart)
            {
                breakDuration += whenDoesHeStart - tasks[i].second;
                whenDoesHeStart = tasks[i].second;
            }

            whenDoesHeStart -= tasks[i].first;
        }
        // breakDuration += whenDoesHeStart;

        for (auto q : tasks)
            cout << q.second << ' ';
        cout << '\n';
        
        if (whenDoesHeStart < 0)
            cout << "ERROR\n";
        else cout << whenDoesHeStart << ' ' << breakDuration << '\n';
    }
    
    return 0;
}