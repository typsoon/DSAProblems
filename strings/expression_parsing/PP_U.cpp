#include<iostream>
#include<map>

using namespace std;

class stack
{
private:
    long long * data;
    int size;
    int maxsize; 
public:
    void push(const long long &x);
    long long pop();
    long long top();
    bool empty();
    bool full();
    void clear();
    void resize(int n);

    stack();
    stack(int n);
    ~stack();
};

void stack::push(const long long &x)
{
    if(full())
        throw((string) "PUSH");

    data[size++] = x;
}

long long stack::pop()
{
    if(empty())
        throw((string) "POP");

    return data[--size];
}

long long stack::top()
{
    if(empty())
        throw ((string) "TOP");

    return data[size-1];
}

bool stack::empty()
{
    return (size == 0);
}

bool stack::full()
{
    return (size == maxsize);
}

void stack::resize(int n)
{
    if(n > maxsize)
    {
        // data = (long long*) realloc(data, n*sizeof(long long));
        long long * temp = new long long[n];
        for(int i=0;i < size;i++)
            temp[i] = data[i];

        delete[] data;
        data = temp;
        
        maxsize = n;
    }
}

void stack::clear()
{
    size = 0;
}

stack::stack()
{
    size = 0;
    maxsize = 15;
    data = new long long[15];
}

stack::stack(int n)
{
    size = 0;
    maxsize = n;
    data = new long long[n];
}

stack::~stack()
{
    delete[] data;
}

constexpr long long MAXDL = (long long) 1e5+1;

long long operandy[255];

long long power(long long a, long long b)
{
    long long wynik = 1;
    long long base = a;

    while (b)
    {
        if (b % 2)
            wynik *= base;
        
        base = base * base;
        b /= 2;
    }
    
    return wynik;
}

map<char, long long> priorytet =
{
    {'(', -1},
    {'+', 1},
    {'-', 1},
    {'*', 3},
    {'/', 3},
    {'^', 5}
};

long long obliczZONP(string &ONP)
{
    stack zmienne(MAXDL);

    for(int i = 0; i < (int) ONP.length();i++)
    {
        if(isalpha(ONP[i]))
        {
            zmienne.push(operandy[(long long) ONP[i]]);
            continue;
        }

        long long temp = zmienne.top();
        zmienne.pop();

        long long zmieniana = zmienne.top();
        zmienne.pop();

        switch (ONP[i])
        {
        case '+':
            zmieniana += temp;
            break;

        case '-':
            zmieniana -= temp;
            break;

        case '*':
            zmieniana *= temp;
            break;

        case '/':
            if(temp == 0)
                zmieniana = 0;
            else zmieniana /= temp;
            break;
        
        case '^':
            if(temp < 0)
                zmieniana = 1;
            else zmieniana = power(zmieniana, temp);
        }

        zmienne.push(zmieniana);
    }

    return zmienne.top();
}

pair<string, long long> process(string &wyrazenie)
{
    wyrazenie.push_back(')');
    
    stack znaki(MAXDL);
    znaki.push((long long) '(');
    
    string wynik = "";


    for(int i = 0;i < (int) wyrazenie.length();i++)
    {
        if (wyrazenie[i] == '(')
        {
            znaki.push((long long) '(');
            continue;
        }

        if (wyrazenie[i] == ')')
        {
            while ((char) znaki.top() != '(')
            {
                wynik.push_back((char) znaki.top());
                znaki.pop();
            }

            znaki.pop();
            continue;
        }
        
        if (isalpha(wyrazenie[i]))
        {
            wynik.push_back(wyrazenie[i]);
            continue;
        }
        
        while (priorytet[wyrazenie[i]] <= priorytet[znaki.top()])
        {
            wynik.push_back((char) znaki.top());
            znaki.pop();
        }

        znaki.push((long long) wyrazenie[i]);
    }

    wyrazenie.pop_back();
    return {wynik, obliczZONP(wynik)};
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    int z;
    cin >> z;

    while (z--)
    {
        int w;

        for(int i = 0; i < 26;i++)
            cin >> operandy[(long long)'a'+i];

        cin >> w;

        while (w--)
        {
            string wyrazenie;

            cin >> wyrazenie;

            auto odp = process(wyrazenie);

            cout << odp.first << '\n' << odp.second << '\n';
        }
                
    }

    return 0;
}