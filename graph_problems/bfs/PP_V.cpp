#include<iostream>

using namespace std;

class point
{
private:
    int x, y;
public:
    int getX();
    int getY();
    void print();

    point();
    point(int a, int b);
};

int point::getX()
{
    return x;
}

int point::getY()
{
    return y;
}

void point::print()
{
    cout << x << ' ' << y << '\n';
}

point::point()
{
    x = 0;
    y = 0;
}

point::point(int a, int b)
{
    x = a;
    y = b;
}


class queue
{
private:
    point * data;
    int size;
    int maxsize;
    int first, last;
public:
    void enqueue(const point &x);
    point dequeue();
    point front();
    bool empty();
    bool full();
    void clear();
    void resize(int n);

    queue();
    queue(int n);
    ~queue();
};

void queue::enqueue(const point &x)
{
    if (full())
        throw((string) "ENQUEUE");
    
    size++;
    data[last++] = x;

    last %= maxsize;
}

point queue::dequeue()
{
    if(empty())
        throw((string) "DEQUEUE");

    size--;
    point temp = data[first++];

    first %= maxsize;
    return temp;
}

point queue::front()
{
    if(empty())
        throw((string) "FRONT");

    return data[first];
}

bool queue::empty()
{
    return (size == 0);
}

bool queue::full()
{
    return (size == maxsize);
}

void queue::clear()
{
    size = 0;
    first = last = 0;   
}

void queue::resize(int n)
{
    if(n > maxsize)
    {
        point * temp = new point[n];
        for(int i = 0;i < size;i++)
            temp[i] = data[(i+first) % maxsize];

        delete[] data;
        data = temp;

        maxsize = n;
        last = size;
        first = 0;
    }
}

queue::queue()
{
    first = last = 0;
    size = 0;
    maxsize = 15;
    data = new point[15];
}

queue::queue(int n)
{
    first = last = 0;
    size = 0;
    maxsize = n;
    data = new point[n];
}

queue::~queue()
{
    delete[] data;
}

constexpr int maxn = 2e3+3;

int n,m;
int M[maxn][maxn];
pair<int, int> odp[maxn][maxn];


void BFS(point start)
{
    point aktv;
    queue kolejka(4*maxn); 
    
    odp[start.getX()][start.getY()] = {0, M[start.getX()][start.getY()]};
    kolejka.enqueue(start);

// W i K to wspolrzedne pola do ktorego przechodzimy
    auto przejdz = [&aktv, &kolejka](int W, int K)
    {
        if(W < 0 || W >= n)
            return;

        if(K < 0 || K >= m)
            return;

        if(M[W][K] == -1)
            return;

        auto TempPr = odp[aktv.getX()][aktv.getY()];
        
        if(odp[W][K].first == -1)
        {
            odp[W][K].first = TempPr.first + 1;

            if(M[W][K] >= TempPr.second)
                odp[W][K].second = M[W][K];
            else odp[W][K].second = TempPr.second;

            kolejka.enqueue(point(W,K));
            return;
        }

        if(odp[W][K].first == TempPr.first+1)
        {
            if(TempPr.second > odp[W][K].second)
                return;

            if(TempPr.second > M[W][K])
                odp[W][K].second = TempPr.second;
            else odp[W][K].second = M[W][K];
        }
    };

    while (!kolejka.empty())
    {
        aktv = kolejka.front();   

        przejdz(aktv.getX()+1, aktv.getY());
        przejdz(aktv.getX(), aktv.getY()+1);
        przejdz(aktv.getX()-1, aktv.getY());
        przejdz(aktv.getX(), aktv.getY()-1);

        kolejka.dequeue();
    }
}


int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    int z;
    cin >> z;

    while (z--)
    {
        cin >> n >> m;

        for(int w = 0; w < n;w++)
            for (int k = 0; k < m; k++)
            {
                cin >> M[w][k];
                odp[w][k] = {-1, -1};
            }
        
        pair<int,int> start;
        cin >> start.first >> start.second;

        BFS({start.first-1, start.second-1});

        for(int w = 0; w < n;w++)
        {
            for (int k = 0; k < m; k++)
                cout << odp[w][k].first << ' ';
            
            cout << '\n';
        }
            
        for(int w = 0; w < n;w++)
        {
            for (int k = 0; k < m; k++)
                cout << odp[w][k].second << ' ';
            
            cout << '\n';
        }

        cout<<'\n';
    }
    

    return 0;
}