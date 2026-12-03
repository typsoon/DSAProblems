#include<iostream>

using namespace std;

constexpr int rozmiar = 128;

class vector
{
private:
    string * tab;
    int capacity = 0;
    int size = 0;

    void doubleCapacity();
public:
    void add(string x);
    int getSize();
    void resize(int s);
    void clear();
    void insert(int i, string x);
    void erase(int i);

    string& operator[] (int i);
    void operator = (vector &t);

    void insertSort();
    void sort(int i);

    // void operator << (ostream &stream);

    operator bool ();
    bool operator ! ();

    // vector(int a = 4, int b = 0, string c = "");
    // vector();
    vector(int a, int b, string c);
    vector(vector &t);
    ~vector();
};

// a to capacity, b to size a c to string
vector::vector(int a = 4, int b = 0, string c = "")
{
    tab = new string[a];

    capacity = a;
    size = b;

    for(int i = 0;i < b;i++)
        tab[i] = c;
}

vector::vector(vector &t)
{
    tab = new string[1];
    *this = t;
}

// vector::vector()
// {
//     tab = new string[1];
//     vector a(4);

//     *this = a;
// }

void vector::insertSort()
{
    for(int i = 1; i < size;i++)
    {
        string temp = tab[i];
        int poz;
        for(poz = i;poz > 0 && tab[poz-1] > temp;poz--)
            tab[poz] = tab[poz-1];

        tab[poz] = temp;
    }
}

constexpr int Minus = 32;

void vector::sort(int i)
{
    if(size < 60)
    {
        insertSort();
        return;
    }

    vector wiadra[rozmiar - Minus];

//  Utworz wiadra
    for(int poz = 0; poz < size; poz++)
    {
        if(i < (int) tab[poz].length())
            wiadra[(int) tab[poz][i] - Minus].add(tab[poz]);
        else wiadra[' '].add(tab[poz]);
    }

// posortuj wiadra i przepisz je do vectora
    int pozWPosort = 0;
    for(int poz = ' ' - Minus;poz < rozmiar - Minus;poz++)
    {
        wiadra[poz].sort(i+1);

        for(int pozWVector = 0;pozWVector < wiadra[poz].size; pozWVector++)
            tab[pozWPosort++] = wiadra[poz].tab[pozWVector];
    }       
}

void vector::doubleCapacity()
{
    string * newtab;
    if(capacity < 0)
    {
        newtab = new string[1];
        capacity = 1;
    }
    else
    {
        newtab = new string[2*capacity];
        capacity *= 2;
    }

    for(int i = 0;i < size;i++)
        newtab[i] = tab[i];

    delete[] tab;
    tab = newtab;
}

void vector::add(string x)
{
    if(size == capacity)
        doubleCapacity();

    tab[size++] = x;
}

int vector::getSize()
{
    return size;
}

void vector::resize(int s)
{
    while (s > capacity)
        doubleCapacity();

    for(int i = size; i < s;i++)
        tab[i] = "";
    
    size = s;
}

void vector::clear()
{
    size = 0;
}

void vector::insert(int i, string x)
{
    if(i > size || i < 0)
        return;

    if(size == capacity)
        doubleCapacity();

    for(int t = size; t > i;t--)
        tab[t] = tab[t-1];
    
    tab[i] = x;
    size++;
}

void vector::erase(int i)
{
    if(i < 0 || i >= size)
        return;

    for(int t = i;t < size-1;t++)
        tab[t] = tab[t+1];

    size--;
}

string& vector::operator [] (int i)
{
    if(i >= size || i < 0)
        return tab[size-1];

    return tab[i];
}

void vector::operator = (vector &t)
{
    string * newtab = new string[t.capacity];

    capacity = t.capacity;
    size = t.size;

    for(int i = 0;i < t.size;i++)
        newtab[i] = t.tab[i];

    delete[] tab;
    tab = newtab;
}

vector::operator bool ()
{
    return (size > 0);
}

bool vector::operator ! ()
{
    return (size == 0);
}

vector::~vector()
{
    delete[] tab;
}


ostream& operator<<(ostream &stream, vector &A)
{
    for(int i = 0; i < A.getSize();i++)
        stream << A[i] << " ";

    return stream;
}

istream& operator>>(istream &stream, vector &A)
{
    for(int i = 0; i < A.getSize();i++)
        stream >> A[i];

    return stream;
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    int z;

    cin >> z;

    while (z--)
    {
        int n;
        cin >> n;
        vector V(n, n);

        cin >> V;
        V.sort(0);
    
        cout << V << '\n';
    }
    

    return 0;
}