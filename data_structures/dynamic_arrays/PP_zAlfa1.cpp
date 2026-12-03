#include<iostream>

using namespace std;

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
    // void operator << (ostream &stream); 

    operator bool ();
    bool operator ! ();

    // vector(int a = 4, int b = 0, string c = "");
    vector(int a, int b, string c);
    vector(vector &t);
    ~vector();
};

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


void insertionSort(vector tab[], int n) {
   for(int a = 1; a < n; ++a)    {
      vector c = tab[a];
      int x = a;
      for(;x > 0 && c[0] < tab[x-1][0]; x--)       {
         tab[x] = tab[x-1];
         tab[x-1] = c;
      }
   }
}

int main() {
   ios_base::sync_with_stdio(false);
   vector data;
   if (!data) cout << "Lista jest pusta." << endl;

   for(int i=0; i<8; ++i) data.add("kkk");

   if (data) {
      for(int i=0; i<8; ++i) cout << data[i] << " ";
      cout << endl;
   }
   vector data2(80);
   data2.resize(8);
   data2[0] = "a";
   data2[1] = "A";
   data2[2] = "b";
   data2[3] = "B";
   data2[4] = "c";
   data2[5] = "d";
   data2[6] = "e";
   data2[7] = "f";

   cout << data2 << " " << data2.getSize() << endl;
   data2.insert(11, "ala");
   data2.insert(8, "koza");
   data2.insert(5, "Viola");
   cout << data2 << " " << data2.getSize() << endl;

   vector data3(data2);
   data3.erase(13);
   data3.erase(5);
   cout << data3 << " " << data3.getSize() << endl;
   cout << data3[5] << endl;

   vector data4(200, 5, "Karolina");
   cout << data4 << " " << data4.getSize() << endl;
   cin >> data4;
   cout << data4 << " " << data4.getSize() << endl;

   data4 = data;
   cout << data4 << " " << data4.getSize() << endl;
   data4.clear();
   data4.insert(0, "worek");
   cout << data4 << " " << data4.getSize() << endl;

   data2 = data2;
   data2[0] = "Tatry";
   cout << data2 << " " << data2.getSize() << endl;

   vector data5 = data2;
   data5.resize(5);
   data5[0] = "abecadlo";
   cout << data5 << " " << data5.getSize() << endl;

   vector tab[6];
   tab[0] = data;
   tab[1] = data2;
   tab[2] = data3;
   tab[3] = data4;
   tab[4] = data5;

   tab[1][0] = "mysza";
   tab[2][0] = "kot";

   insertionSort(tab, 5);
   cout << tab[0] << endl;
   cout << tab[1] << endl;
   cout << tab[2] << endl;
   cout << tab[3] << endl;
   cout << tab[4] << endl;
   cout << data2 << endl;
   return 0;
}