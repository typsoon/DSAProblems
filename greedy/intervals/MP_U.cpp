#include<bits/stdc++.h>

using namespace std;

constexpr int maxn = 1e6+10;

template<typename T>
class my_priority_queue
{   
    private:
        vector<T> data;

        // this has to be true when a < b
        const function<bool(T, T)> comparator;

        void upHeap(int index)
        {
            if (index <= 0)
                return;

            int parentInd = (index-1)/2;
            if (! comparator(data[index], data[parentInd]))
            {
                swap(data[index], data[parentInd]);
                upHeap(parentInd);
            }
        };

        void downHeap(int index)
        {
            if (2*index+1 >= data.size())
                return;

            int indOfSwap = (2*index+2 >= data.size() || !comparator(data[2*index+1], data[2*index+2])) ? 2*index+1 : 2*index+2;

            if (comparator(data[index], data[indOfSwap]))
            {
                swap(data[index], data[indOfSwap]);
                downHeap(indOfSwap);
            }
        };
    public:
        T getMax() {return data[0];}

        T deleteMax() {
            T max = getMax();
            data[0] = data.back();
            data.pop_back(); 
            downHeap(0);

            return max;
        }

        bool empty() const {
            return data.empty();
        }

        void insert(T element)
        {
            data.push_back(element);
            upHeap(data.size()-1);
        }

        my_priority_queue(int n, function<bool(T, T)> comparator) : comparator(comparator) {
            data.reserve(n);
        };
};

struct vertex
{
    int number;
    pair<int, int> start, end, answer;

    vertex(const int & number, pair<int, int> start, pair<int, int> end) : number(number), start(start), end(end) {};
};


vector<vector<vertex*>> bucketSortByX(int n, const vector<vertex>::iterator &begin, const vector<vertex>::iterator &end)
{
    vector<vector<vertex*>> buckets(n+10);

    for_each(begin, end, [&buckets](vertex& v) {
        buckets[v.start.first].push_back(&v);
    });

    return buckets;
}

vector<vector<vertex*>>  bucketSortByY(int n, const vector<vertex>::iterator &begin, const vector<vertex>::iterator &end)
{
    vector<vector<vertex*>> buckets(n+10);

    for_each(begin, end, [&buckets](vertex& v) {
        buckets[v.start.second].push_back(&v);
    });

    return buckets;
}


int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    int z;

    cin >> z;

    while (z--)
    {
        size_t n;

        cin >> n;

        vector<vertex> vertices;
        vertices.reserve(n);     
    
        for (size_t i = 0; i < n; i++)
        {
            pair<int, int> ab, cd;

            cin >> ab.first >> ab.second;
            cin >> cd.first >> cd.second;

            vertices.emplace_back(i, ab, cd);    
        }

        try
        {        
            auto bucketsX = bucketSortByX(n, vertices.begin(), vertices.end());
            my_priority_queue<vertex*> assignX(n, [](vertex * first, vertex * second)
            {
                return first->end.first >= second->end.first;
            });

            int bucketIndex = 1;
            for (int bucketIndex = 1; bucketIndex <= n; bucketIndex++)
            {
                for_each(bucketsX[bucketIndex].begin(), bucketsX[bucketIndex].end(), [&assignX](vertex* temp){
                    assignX.insert(temp);
                });

                if (!assignX.empty() && assignX.getMax()->end.first >= bucketIndex)
                {
                    assignX.getMax()->answer.first = bucketIndex;
                    assignX.deleteMax();
                }
            }
            if (!assignX.empty())
                throw (string) "ERROR";
            

            auto bucketsY = bucketSortByY(n, vertices.begin(), vertices.end());
            my_priority_queue<vertex*> assignY(n,
            [](vertex * first, vertex * second)
            {
                return first->end.second >= second->end.second;
            });
            
            bucketIndex = 1;
            for (int bucketIndex = 1; bucketIndex <= n; bucketIndex++)
            {
                for_each(bucketsY[bucketIndex].begin(), bucketsY[bucketIndex].end(), [&assignY](vertex* temp){
                    assignY.insert(temp);
                });

                if (!assignY.empty() && assignY.getMax()->end.second >= bucketIndex)
                { 
                    assignY.getMax()->answer.second = bucketIndex;
                    assignY.deleteMax();
                }
            }
            if (!assignY.empty())
                throw (string) "ERROR";

            for (auto &&i : vertices)
            {
                cout << i.answer.first << ' ' << i.answer.second << '\n';   
            }   
        }
        catch(string error)
        {
            cout << error << '\n';
        }
    }
    
    return 0;
}