#include<bits/stdc++.h>
 
using namespace std;
 
void insertSort(const vector<int*> &tab)
{
    for (int i = 1; i < (int)tab.size(); i++)
    {
        int val = *tab[i];
        int j = i;
        for (; j >= 1 && *tab[j-1] > val; j--)
            *tab[j] = *tab[j-1];
 
        *tab[j] = val;
    }
}
 
void partition(vector<int> &numbers, const int start, const int end, const int pivot, vector<int> &smaller, vector<int> &greater)
{
    for(int i = start; i <= end;i++)
    {
        if (numbers[i] < pivot)
            smaller.push_back(numbers[i]);
        else if (numbers[i] > pivot)
            greater.push_back(numbers[i]);
    }
}
 
// end is the index of the last number to be evaluated
int magicFives(vector<int> &numbers, const int start, const int end, int k)
{
    int rangeSize = end- start+1;
    if (rangeSize < 50)
    {
        sort(numbers.begin() + start, numbers.begin()+end+1);
        return numbers[start + k-1];
    }
 
    int partSize = (rangeSize +4)/5;
    for (int i = start; i < start+partSize; i++)
    {
        vector<int*> toSort;
        for (int ind = i; ind <= end; ind += partSize)
            toSort.push_back(&numbers[ind]);
 
        insertSort(toSort);
    }
 
    int pivot = magicFives(numbers, start+2*partSize, start+3*partSize-1, partSize/2);
 
    vector<int> smaller;
    vector<int> greater;
    partition(numbers, start, end, pivot, smaller, greater);
 
    if (k <= smaller.size())
    {
        greater.clear();
        return magicFives(smaller, 0, smaller.size()-1, k);
    }
 
    if (k <= rangeSize - greater.size())
        return pivot;
 
    smaller.clear();
 
    return magicFives(greater, 0, greater.size()-1, k - (rangeSize - greater.size()));
}
 
int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
 
    int z;
 
    cin >> z;
 
    while (z--)
    {
        int n, k;
 
        cin >> n >> k;
 
        vector<int> numbers(n);
 
        for (int i = 0; i < n; i++)
            cin >> numbers[i];
 
        cout << magicFives(numbers, 0, n-1, k) << '\n';
    }
 
    return 0;
}