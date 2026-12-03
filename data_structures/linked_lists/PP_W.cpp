#include<iostream>
#include <string>
using namespace std;
#include<iostream>

using namespace std;

class monkey
{   
private:
    string name;
    monkey * next;

public:
    monkey();
    monkey(string str);

    friend class list;
};

monkey::monkey(string str){ name = str;}

monkey::monkey(){ name = "";}

class list
{
private:
    monkey * first = nullptr;
    int size = 0;
    void DelFromPtr(monkey * PrevPtr);
    void DelFirst();
    monkey * ithPointer(int i);

public:
    void front(string name); // dodaje małpkę o imieniu name na początek listy.
    void back(string name);  // dodaje małpkę o imieniu name na koniec listy.
    void add(string name, int i);    // dodaje małpkę o imieniu name na pozycję i.
    void del(string name);   // usuwa małpkę o imieniu name.
    void change(int i, int j);   // zmienia pozycję małpki i-tej na pozycję j-tą.
    void print();    // wypisuje imiona małpek w jednej linii oddzielone spacjami.
    void reverse();  // odwraca listę.
    void clean();    // usuwa elementy listy.
    ~list();
};

// OK
void list::DelFirst()
{
    monkey * tmp = first;
    first = first->next;
    delete tmp;

    size--;
}

// OK
void list::DelFromPtr(monkey * PrevPtr)
{
    monkey * tmp = PrevPtr->next;
    PrevPtr->next = tmp->next;
    delete tmp;
    
    size--;
}

// OK
monkey * list::ithPointer(int i)
{
    monkey * tmp = first;

    for(int u = 1; u < i;u++)
        tmp = tmp->next;
    
    return tmp;
}

//  dodaje małpkę o imieniu name na początek listy. OK
void list::front(string name)
{
    monkey * added = new monkey(name);
    
    added->next = first;

    first = added;
    size++;
}

//  dodaje małpkę o imieniu name na koniec listy. OK
void list::back(string name)
{
    if(first == nullptr)
    {
        front(name);
        return;
    }

    monkey * added = new monkey(name);
    added->next = nullptr;

    monkey * last = first;

    while (last->next != nullptr)
        last = last->next;        

    last->next = added;
    size++;
}

//  dodaje małpkę o imieniu name na pozycję i. OK
void list::add(string name, int i)
{  
    // Tutaj zmiana
    if(i < 1 || i > size)
    {
        back(name);
        return;   
    }
    
    if(i == 1)
    {
        front(name);
        return;
    }

    monkey * PrevDest = ithPointer(i-1);

    monkey * added = new monkey(name);
    added->next = PrevDest->next;
    
    PrevDest->next = added;

    size++;
}    

//  usuwa małpkę o imieniu name. OK
void list::del(string name)
{
    auto error = [name]{cout << "BLAD " << name << '\n';};

    if(first == nullptr)
    {
        error();
        return;
    }

    if(first->name == name)
    {
        DelFirst();
        return;
    }

    monkey * BeforeDeleted = first;

    while (BeforeDeleted->next != nullptr && BeforeDeleted->next->name != name)
        BeforeDeleted = BeforeDeleted->next;

    if(BeforeDeleted->next == nullptr)
    {
        error();
        return;
    }

    DelFromPtr(BeforeDeleted);
}   

//  zmienia pozycję małpki i-tej na pozycję j-tą.
void list::change(int i, int j)
{
    if(i < 1 || i > size)
    {
        cout << "BLAD " << i << '\n';
        return;
    }

    if(i == 1)
    {
        string tmp = first->name;
        DelFirst();
        add(tmp, j);
        return;
    }

    monkey * PreMoving = ithPointer(i-1); 

    string tmp = PreMoving->next->name;
    DelFromPtr(PreMoving);

    add(tmp, j);
}

//  wypisuje imiona małpek w jednej linii oddzielone spacjami. OK
void list::print()
{
    if(first == nullptr)
        cout << "PUSTY";

    monkey * actPtr = first;

    while (actPtr != nullptr)
    {
        cout << actPtr->name << " ";
        actPtr = actPtr->next;
    }
    
    cout << '\n';
}

//  odwraca listę.
void list::reverse()
{
    if(first == nullptr || first->next == nullptr)
        return;

    monkey * prev = first;
    monkey * act = first->next;

    while (act != nullptr)
    {
        monkey * tmp = prev;
    
        prev = act;
        act = act->next;

        prev->next = tmp;
    }

    first->next = nullptr;
    first = prev;
}

//  usuwa elementy listy. OK
void list::clean()
{
    while (first != nullptr)
        DelFirst();
}

list::~list()
{
    clean();
}


int main()
{
   ios_base::sync_with_stdio(false);

   int z, n, a, b, numer;
   string operation, name;

   monkey p1;
   monkey p2("ala");

   cin >> z;
   while (z--)
   {
      list L;
      cin >> n;
      while (n--)
      {
         cin >> operation;
         if (operation == "GORA")
         {
            cin >> name; L.back(name);
         }
         else if (operation == "DOL")
         {
            cin >> name; L.front(name);
         }
         else if (operation == "ZMIEN")
         {
            cin >> a >> b; L.change(a,b);
         }
         else if (operation == "DODAJ")
         {
            cin >> name >> numer; L.add(name,numer);
         }
         else if (operation == "USUN")
         {
            cin >> name; L.del(name);
         }
         else if (operation == "WYPISZ")  L.print();
         else if (operation == "ODWROC")  L.reverse();
         else if (operation == "KONIEC")  L.clean();
      }
   }
   return 0;
}