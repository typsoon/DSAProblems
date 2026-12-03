#include<iostream>
#include<string>
using namespace std;
#include<iostream>
#include<string>

using namespace std;

template <typename C>
class stack
{
private:
    template<typename U, class O>
    friend class stackMin;

    C * tab;
    int capacity = 0;
    int size = 0;

// Jak true to podwajaj inaczej dziel na pol
    void changeCapacity(bool doubleC);
public:

    void push (C x);
    bool pop();
    C top();
    void clear();
    bool empty();

    stack(int a = 4);
    ~stack();
};

template <typename C>
void stack<C>::changeCapacity(bool doubleC)
{
    C * newtab;
    if(capacity < 0)
    {
        newtab = new C[1];
        capacity = 1;
    }
    else
    {   
        if(doubleC)
            capacity *= 2;
        else capacity/=2;
            
        newtab = new C[capacity];
    }

    int t = std::min(size, capacity);

    for(int i = 0;i < t;i++)
        newtab[i] = tab[i];


    delete[] tab;
    tab = newtab;
}

template <typename C>
void stack<C>::push(C x)
{
    if(size == capacity)
        changeCapacity(true);

    tab[size++] = x;
}

template <typename C>
bool stack<C>::pop()
{
    if(empty())
        return false;
    
    size--;
    // if(size == capacity)
        // changeCapacity(false);

    return true;
}

template <typename C>
C stack<C>::top()
{
    return tab[size-1];
}

template <typename C>
void stack<C>::clear()
{
    size = 0;
}

template <typename C>
bool stack<C>::empty()
{
    return size == 0;
}

template <typename C>
stack<C>::stack(int a)
{
    capacity = a;
    tab = new C[a];
}

template <typename C>
stack<C>::~stack()
{
    delete[] tab;
}

template<typename C, class O>
class stackMin
{
private:
    O cmp;
    stack<C> realStack;
    stack<C> minSt;
public:
    void push (C x);
    bool pop();
    C top();
    C min();
    void clear();
    bool empty();

    stackMin(int a = 4);
};

template<typename C, class O>
void stackMin<C, O>::push(C x)
{
    // O(a, b) to a < b
    if(minSt.empty() || cmp(minSt.top(), x) == false)
        minSt.push(x);
    
    realStack.push(x);
}

template<typename C, class O>
bool stackMin<C, O>::pop() 
{
    if(realStack.empty()) return false;

    if(minSt.top() == realStack.top())
        minSt.pop();
    
    return realStack.pop();
}

template<typename C, class O>
C stackMin<C, O>::top()
{
    return realStack.top();
}

template<typename C, class O>
C stackMin<C, O>::min()
{
    return minSt.top();
}

template<typename C, class O>
void stackMin<C, O>::clear()
{
    realStack.clear();
    minSt.clear();
}

template<typename C, class O>
bool stackMin<C, O>::empty()
{
    return realStack.empty();
}

template<typename C, class O>
stackMin<C, O>::stackMin(int a)
{
    realStack.capacity = a;
    delete[] realStack.tab;
    realStack.tab = new C[a];

    minSt.capacity = a;
    delete[] minSt.tab;
    minSt.tab = new C[a];
}


template<typename C>
class queue
{
private:
    template<typename U, class T>
    friend class queueMin;

    C * data;
    int size = 0;
    int capacity = 0;
    int first = 0;

    void doubleSize();
    C back();
    bool popBack();
public:

    void enqueue(C x);
    bool dequeue();
    C front();
    void clear();
    bool empty();

    queue(int a = 4);
    ~queue();
};

template<typename C>
C queue<C>::back()
{
    return data[(first+size-1) % capacity];
}

template<typename C>
bool queue<C>::popBack()
{
    if(empty())
        return false;
    
    size--;
    return true;
}

template<typename C>
void queue<C>::doubleSize()
{
    int oldCapacity = capacity;
    capacity *= 2;
    C * newData = new C[capacity];

    for(int i = 0; i != size; i++)
        newData[i] = data[(first+i) % oldCapacity];

    delete[] data;
    data = newData;
    first = 0;
}

template<typename C>
void queue<C>::enqueue(C x)
{
    if(size == capacity)
        doubleSize();
    
    data[(first+ (size++)) % capacity] = x;
}

template<typename C>
bool queue<C>::dequeue()
{
    if(empty())
        return false;

    first = (first+1) % capacity;
    size--;
    return true;
}

template<typename C>
C queue<C>::front()
{
    return data[first % capacity];
}

template<typename C>
void queue<C>::clear()
{
    size = 0;
    first = 0;
}

template<typename C>
bool queue<C>::empty()
{
    return size == 0;
}

template<typename C>
queue<C>::queue(int a)
{
    capacity = a;
    data = new C[a];    
}

template<typename C>
queue<C>::~queue()
{
    delete[] data;
}

template<typename C, class O>
class queueMin
{
private:
    O cmp;
    queue<C> minQu;
    queue<C> realQueue;
public:
    void enqueue(C x); 
    bool dequeue();
    C front();
    C min();
    void clear();
    bool empty();

    queueMin(int a = 4);
};

template<typename C, class O>
void queueMin<C, O>::enqueue(C x)
{
    // O(a, b) to a < b
    while (!minQu.empty() && cmp(x, minQu.back()) == true)
        minQu.popBack();
    minQu.enqueue(x);
    
    realQueue.enqueue(x);
}

template<typename C, class O>
bool queueMin<C, O>::dequeue()
{
    if(empty())
        return false;

    if(realQueue.front() == minQu.front())
        minQu.dequeue();

    return realQueue.dequeue();
}

template<typename C, class O>
C queueMin<C, O>::front()
{
    return realQueue.front();
}

template<typename C, class O>
C queueMin<C, O>::min()
{
    return minQu.front();
}

template<typename C, class O>
void queueMin<C, O>::clear()
{
    realQueue.clear();
    minQu.clear();
}

template<typename C, class O>
bool queueMin<C, O>::empty()
{
    return realQueue.empty();
}


template<typename C, class O>
queueMin<C, O>::queueMin(int a)
{
    realQueue.capacity = a;
    delete[] realQueue.data;
    realQueue.data = new C[a];

    minQu.capacity = a;
    delete[] minQu.data;
    minQu.data = new C[a];
}

// ====================================================

template<typename C>
class myPair
{
    public:
    C first, second;
};

template<typename C, class O>
void solveStack(stackMin<C, O> & S, int n)
{
    string task;

    while (n--)
    {
        cin >> task;

        if(task == "push")
        {
            C what;
            cin >> what;
            S.push(what);
        }
        else if (task == "pop")
        {
            if(S.empty())
                cout<<"ERROR\n";
            else cout << S.top() << '\n';
            S.pop();
        }
        else if (task == "top")
        {
            if(S.empty())
                cout << "EMPTY\n";
            else cout << S.top() << '\n';
        }
        else if (task == "min")
        {
            if(S.empty())
                cout << "EMPTY\n";
            else cout << S.min() << '\n';
        }
        else if (task == "clear")
        {
            S.clear();
        }
        else if (task == "empty")
        {
            if(S.empty()) cout << "YES\n";
            else cout << "NO\n";
        }
    }
}

template<typename C, class O>
void solveQueue(queueMin<C, O> & S, int n)
{
    string task;

    while (n--)
    {
        cin >> task;

        if (task == "enqueue")
        {
            C what;
            cin >> what;
            S.enqueue(what);
        }
        else if (task == "dequeue")
        {
            if(S.empty())
                cout<<"ERROR\n";
            else cout << S.front() << '\n';
            S.dequeue();
        }
        else if (task == "front")
        {
            if(S.empty())
                cout << "EMPTY\n";
            else cout << S.front() << '\n';
        }
        else if (task == "min")
        {
            if(S.empty())
                cout << "EMPTY\n";
            else cout << S.min() << '\n';            
        }
        else if (task == "clear")
        {
            S.clear();
        }
        else if (task == "empty")
        {
            if(S.empty()) cout << "YES\n";
            else cout << "NO\n";
        }
    }
}


class CmpInt {
   public:
      bool operator()(const int & a, const int & b) {return abs(a) < abs(b);  }
};

class CmpString {
   public:
      bool operator()(const string& a, const string& b)  {
        if (a.size() == b.size())  return a < b;
        return a.size() < b.size();
      }
};

int main() {
   ios_base::sync_with_stdio(false);
   int z, n;
   string s, t;

   myPair<int> x;
   myPair< stackMin<int, CmpInt> > p;

   p.first.push(-5);
   p.first.push(-15);
   p.second.push(-7);
   p.second.push(3);

   cout << p.first.top() << " " << p.second.top() << endl;
   cout << p.first.min() << " " << p.second.min() << endl;

   cin >> z;
   while (z--) {
       cin >> n >> s >> t;
       if (t == "STACK") {
      switch(s[0]) {
         case 'I': { stackMin<int, CmpInt> S;    solveStack(S, n); break; }
         case 'S': { stackMin<string, CmpString> S; solveStack(S, n); break; }
         case 'D': { stackMin<double, greater<double> > S; solveStack(S, n); break; }
      }
       }
       else {      //if (t == "QUEUE")
      switch(s[0]) {
         case 'I': { queueMin<int, CmpInt> Q;    solveQueue(Q, n); break; }
         case 'S': { queueMin<string, CmpString> Q; solveQueue(Q, n); break; }
         case 'D': { queueMin<double, greater<double> > Q; solveQueue(Q, n); break; }
      }
       }
   }
   return 0;
}
