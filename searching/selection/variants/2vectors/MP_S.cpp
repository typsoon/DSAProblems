#include<bits/stdc++.h>

using namespace std;

#define smallerSize sizes.first
#define greaterSize sizes.second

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

struct sizes
{
    int S1, S2, S3;

    sizes(int S1, int S2, int S3) : S1(S1), S2(S2), S3(S3) {}
};

pair<int, int> partition(vector<int> &numbers, int start, int end, const int pivot)
{
    int p = start;
    int temp;

    pair<int, int> answer = {0, 0};

    for (int i = start; i <= end ; i++)
    {
        if (numbers[i] < pivot)
            answer.first++;
        else if (numbers[i] > pivot) answer.second++;
    }

    while (p < end) 
    {
        if (numbers[p] < pivot) 
        {
            temp = numbers[p];
            numbers[p] = numbers[start];
            numbers[start] = temp;
            start++;
            p++;
        } 
        else if (numbers[p] == pivot) p++;
        else 
        {
            temp = numbers[p];
            numbers[p] = numbers[end];
            numbers[end] = temp;
            end--;
        }
    }

    return answer;
}

// end is the index of the last number to be evaluated
int magicFives(vector<int> &numbers, const int start, const int end, const int k)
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
        toSort.reserve(5);
        for (int ind = i; ind <= end; ind += partSize)
            toSort.push_back(&numbers[ind]);
        
        insertSort(toSort);
    }

    int pivot = magicFives(numbers, start+2*partSize, start+3*partSize-1, partSize/2);

    auto sizes = partition(numbers, start, end, pivot);

    if (k <= smallerSize)
        return magicFives(numbers, start, start + smallerSize-1, k);
    
    if (k <= rangeSize - greaterSize)
        return pivot;

    return magicFives(numbers, end-greaterSize+1, end, k - (rangeSize - greaterSize));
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