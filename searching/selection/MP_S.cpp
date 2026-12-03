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

// void partition(vector<int> &numbers, int start, int end, int pivot)
pair<int, int> partition(vector<int> &numbers, const int start, const int end, const int pivot)
{
    vector<int> upperBases(3,0);

    pair<int, int> twoPartsSizes = {0, 0};
    for(int i = start; i <= end;i++)
    {
        if (numbers[i] < pivot)
            twoPartsSizes.first++;
        else if (numbers[i] == pivot) 
            twoPartsSizes.second++;
    }

    upperBases[0] = twoPartsSizes.first;
    upperBases[1] = twoPartsSizes.first + twoPartsSizes.second;
    upperBases[3] = end+1;

    vector<int> temp(end-start+1);

    for (int i = end; i >= start; i--)
    {
        if (numbers[i] < pivot)
            temp[--upperBases[0]] = numbers[i];
        else if (numbers[i] == pivot) 
            temp[--upperBases[1]] = numbers[i];
        else temp[--upperBases[2]] = numbers[i];
    }
    
    copy(temp.begin(), temp.end(), numbers.begin()+start);

    return twoPartsSizes;
}

// end is the index of the last number to be evaluated
int magicFives(vector<int> &numbers, const int start, const int end, int k)
{
    if (end - start < 50)
    {
        sort(numbers.begin() + start, numbers.begin()+end+1);
        return numbers[start + k-1];
    }

    int partSize = ((end-start+1) +4)/5;
    for (int i = start; i < start+partSize; i++)
    {
        vector<int*> toSort;
        for (int ind = i; ind <= end; ind += partSize)
            toSort.push_back(&numbers[ind]);
        
        insertSort(toSort);
    }

    int pivot = magicFives(numbers, start+2*partSize, start+3*partSize-1, partSize/2);

    auto twoPartsSizes = partition(numbers, start, end, pivot);

    if (k <= twoPartsSizes.first)
        return magicFives(numbers, start, start + twoPartsSizes.first-1, k);
    
    if (k <= twoPartsSizes.first + twoPartsSizes.second)
        return pivot;

    return magicFives(numbers, start + twoPartsSizes.first + twoPartsSizes.second, end, k - twoPartsSizes.first - twoPartsSizes.second);
}


int main()
{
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