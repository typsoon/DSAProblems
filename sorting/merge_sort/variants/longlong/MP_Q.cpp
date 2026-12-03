#include<bits/stdc++.h>

using namespace std;

// pivot is the first index of the second part
long long merge(vector<unsigned int> &table, int first, int pivot, int last, long long k)
{
    int firstPartSize = pivot - first;
    int secondPartSize = last - pivot+1;

    long long answer = 0;

    int fir = pivot -1;
    for (int sec = last; sec >= pivot; sec--)
    {
        // TODO: check this
        for (; fir >= first && k + table[fir] < table[sec]; fir--);

        answer += (long long) pivot -1ll - (long long) fir;   
    }

    // Merging takes place there
    vector<unsigned int> newTable;

    fir = first;
    int sec = pivot;
    for (; fir < pivot; fir++)
    {
        // >= because we want descending order
        for (; sec <= last && table[sec] >= table[fir]; sec++)
            newTable.push_back(table[sec]);
        
        newTable.push_back(table[fir]);
    }

    for (; sec <= last; sec++)
        newTable.push_back(table[sec]);
    
    // for (int i = 0; i < newTable.size(); i++)
    //     table[first +i] = newTable[i];
    
    copy(newTable.begin(), newTable.end(), table.begin()+ first);
    // 

    return answer;
}


long long mergeSort(vector<unsigned int> &table, int first, int last, long long k)
{
    if (first == last)
        return 0;
    
    int pivot = (first + last+1) / 2;
    long long answer = 0;

    answer += mergeSort(table, first, pivot-1, k);
    answer += mergeSort(table, pivot, last, k);

    answer += merge(table, first, pivot, last, k);

    return answer;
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
        long long k;

        cin >> n >> k;

        vector<unsigned int> heights(n);

        for (int i = 0; i < n; i++)
            cin >> heights[i];
        
        long long answer = mergeSort(heights, 0, n-1, k);

        for (auto q : heights)
            cout << q << ' ';
        
        cout << '\n' << answer << '\n';
    }   


    return 0;
}