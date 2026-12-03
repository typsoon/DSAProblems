#include<iostream>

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


int main()
{
   ios_base::sync_with_stdio(false);

   point A;
   point B(5,8);
   cout << A.getX() << " " << A.getY() << endl;
   B.print();

  stack S1;
   try{  S1.top(); }
   catch(string s) { cout << "ERROR " << s << endl; }

   try {
      for (long long i = 0; i < 15; ++i) S1.push(i);
      cout << S1.top() << endl;
      S1.push(100);
   } catch(string s) { cout << "ERROR " << s << endl; }

   if (S1.full())  cout << "tak" << endl;
   else            cout << "nie" << endl;

   S1.resize(50);
   try {cout << S1.pop() << " "; }
   catch(string s)  { cout << "ERROR " << s << endl; }

   try {
       for (long long i = 20; i < 30; ++i) S1.push(i);
       cout << S1.top() << endl;
   } catch(string s) { cout << "ERROR " << s << endl; }

   if (S1.full()) cout << "tak" << endl;
   else           cout << "nie" << endl;

   stack S2(100);
   S2.push(5);
   S2.clear();

   if (S2.empty()) cout << "tak" << endl;
   else  cout << "nie" << endl;

   try {
       for (long long i = 0; i < 30; ++i) S2.push(i);
       for (int i = 0; i < 10; ++i) cout << S2.pop() << " ";
       cout << endl;
   } catch(string s) { cout << "ERROR " << s << endl; }

   queue Q1;
   try{
     Q1.dequeue();
     Q1.front();
   } catch(string s) { cout << "ERROR " << s << endl; }

   try {
       for (int i = 1; i < 20; ++i) Q1.enqueue(point(i, i));
       cout << Q1.front().getX() << " ";
   } catch(string s) { cout << "ERROR " << s << endl; }

   if (Q1.full()) cout << "tak" << endl;
   else cout << "nie" << endl;

   try {
       for (int i = 0; i < 10; ++i) {
         point a = Q1.dequeue();
         cout << a.getX() << " " << a.getY() << " ";
       }
   } catch(string s) { cout << "ERROR " << s << endl; }

   try {
       for (int i = 30; i < 39; ++i) Q1.enqueue(point(i, i));
       cout << Q1.front().getY() << " " << endl;
   } catch(string s) { cout << "ERROR " << s << endl; }


   if (Q1.full())  cout << "tak" << endl;
   else            cout << "nie" << endl;


   queue Q2(100);
   if (Q2.empty()) cout << "tak" << endl;
   else            cout << "nie" << endl;

   try {
       for (int i = 1; i < 51; ++i) Q2.enqueue(point(i, i));
   } catch(string s) { cout << "ERROR " << s << endl; }

   try{
       for (int i = 0; i < 10; ++i) {
         point a = Q2.dequeue();
         cout << a.getX() << " " << a.getY() << " ";
       }
   } catch(string s) { cout << "ERROR " << s << endl; }

   return 0;
}