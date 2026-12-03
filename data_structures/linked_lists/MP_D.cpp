#include<iostream>
#include<map>
#include<set>

using namespace std;

template<typename T>
class doubleList;

template<typename T>
class node
{
private:
    // template<typename U>
    // friend ostream &operator<<(ostream &stream, doubleList<U> & L);
    template<typename U>
    friend class doubleList;

    T data;
    node * neighbours[2] = {nullptr, nullptr};
public:
    void insertAfter(node * whatWasBefore, node * inserted) 
    {
        inserted->neighbours[0] = this;
        inserted->neighbours[1] = nullptr;
        next(whatWasBefore) = inserted;
    }

    T getData() {return data;}

    node<T> *& next(node<T> * whereDidIComeFrom) {return neighbours[(neighbours[0] == whereDidIComeFrom)];}
    node(const T init) : data(init) {};
};

template<typename T>
class doubleList
{
private:
    template<typename U>
    friend ostream &operator<<(ostream &stream, doubleList<U> & L);

    string name;
    node<T> * ends[2];
    bool whoIsFirst = 0;
    int size = 0;

    node<T> *& secondLastElement() {return ends[!whoIsFirst]->next(nullptr);}
    node<T> *& lastElement() {return ends[!whoIsFirst];}

    node<T> *& firstElement() {return ends[whoIsFirst];}
    node<T> *& secondElement() {return ends[whoIsFirst]->next(nullptr);}
public:
    void addFirst(T& name) { addFirst(new node<T>(name)); }// dodaje nowy element zawierający name na początek listy.
    void addFirst(node<T>* n); // dodaje element n na początek listy.
    void addLast(T& name) { addLast(new node<T>(name)); } // dodaje nowy element zawierający name na koniec listy.
    void addLast(node<T>* n) 
    {
        reverse();
        addFirst(n);
        reverse();
    }    //  dodaje element n na koniec listy.
    node<T>* detachFront(); // odpina i zwraca pierwszy element listy. Jeśli lista jest pusta zwraca nullptr.
    node<T>* detachLast() 
    {
        reverse();
        auto odp = detachFront();
        reverse(); 
        return odp;   
    }// odpina i zwraca ostatni element listy. Jeśli lista jest pusta zwraca nullptr.
    void reverse() {whoIsFirst = !whoIsFirst;}// odwraca aktualna listę.
    void unionn(doubleList<T>& L); // na koniec aktualnej listy dołącza elementy listę L. Po wykonaniu operacji lista L jest pusta.
    void clean(); // usuwa wszystkie elementy listy.
    bool empty() {return size == 0;}

    doubleList(string NAME) : name(NAME) {};
    ~doubleList();
};

template<typename T>
void doubleList<T>::addFirst(node<T>* n)
{
    if(empty())
    {
        ends[0] = ends[1] = n;
        size = 1;
        return;
    }

    firstElement()->insertAfter(secondElement(), n);
    firstElement() = n;
    size++;
}

template<typename T>
node<T> * doubleList<T>::detachFront()
{
    if (empty())
    throw((string) "you are deleting from empty list");
    else if (size == 1) 
    {
        auto odp = firstElement();
        ends[0] = ends[1] = nullptr;
        size = 0;
        return odp;
    }

    node<T> * temp = firstElement();

    node<T> * newFirst = secondElement();
    newFirst->neighbours[newFirst->neighbours[1] == firstElement()] = nullptr;
    firstElement() = newFirst;

    temp->neighbours[0] = temp->neighbours[1] = nullptr;

    size--;
    return temp;
}

template<typename T>
void doubleList<T>::unionn(doubleList<T>& L)
{
    L.firstElement()->next(L.secondElement()) = lastElement();
    lastElement()->next(secondLastElement()) = L.firstElement();

    lastElement() = L.lastElement();
    size += L.size;

    L.ends[0] = L.ends[1] = nullptr;
    L.size = 0;
}

template<typename T>
void doubleList<T>::clean()
{
    size = 0;

    node<T> * prev = nullptr;
    node<T> * act = ends[0];  
    
    while (act != nullptr)
    {
        node<T> * temp = prev;

        prev = act;
        act = act->next(temp);

        delete prev;
    }
}

template<typename T>
doubleList<T>::~doubleList()
{
    clean();
}

template<typename T>
ostream &operator<<(ostream &stream, doubleList<T> & L)
{
    stream << "\"" << L.name << "\":" << '\n';

    node<T> * act = L.firstElement();
    node<T> * prev = nullptr;
    bool isFirst = true;

    while (act != nullptr)
    {
        if(!isFirst)
            cout << "<-";
        else isFirst = false;

        stream << act->getData();

        auto tmp = prev;
        prev = act;
        act = act->next(tmp);
    }

    stream << '\n';

    return stream;
}

void removeTrain(map<string, doubleList<string>*>& trains, map<string, doubleList<string>*>::iterator what)
{
    delete what->second;
    trains.erase(what);
}

void delFront(map<string, doubleList<string>*> & trains, string &Train1, string &Train2)
{
    map<string, doubleList<string>*>::iterator T2iter = trains.find(Train2);

    auto list = new doubleList<string>(Train1);

    list->addFirst(T2iter->second->detachFront());
    trains[Train1] = list;

    if(T2iter->second->empty())
        removeTrain(trains, T2iter);
}

int main()
{
    int z;
    cin >> z;

    while (z--)
    {
        int n;
        cin >> n;

        map<string, doubleList<string>*> trains;

        while (n--)
        {
            string order;

            cin >> order;

            string Train1, Train2, Train3, Person;

            if (order == "NEW")
            {
                cin >> Train1 >> Person;

                auto list = new doubleList<string>(Train1);
                list->addFirst(Person);
                trains[Train1] = list;
            }
            else if (order == "BACK")
            {
                cin >> Train2 >> Person;
                trains[Train2]->addLast(Person);
            }  // oznacza iż osoba Person dołącza na koniec pociągu o nazwie Train2.
            else if (order == "FRONT")
            {
                cin >> Train2 >> Person;
                trains[Train2]->addFirst(Person);
            }
            else if (order == "PRINT")
            {
                cin >> Train2;
                cout << *trains[Train2];
            }
            else if (order == "REVERSE")
            {
                cin >> Train2;
                trains[Train2]->reverse();
            }
            else if (order == "UNION") // UNION Train2 Train3 // oznacza, iż pociąg o nazwie Train3 dołącza na koñcu pociągu o nazwie Train2 i przestaje istnieć.
            {
                cin >> Train2 >> Train3;
            
                auto T3iter = trains.find(Train3);
                trains[Train2]->unionn(*(T3iter->second));

                removeTrain(trains, T3iter);
            } 
            else if (order == "DELFRONT")
            {
                cin >> Train1 >> Train2;

                delFront(trains, Train1, Train2);
            }
            else if(order == "DELBACK")
            {
                cin >> Train2 >> Train1;

                doubleList<string> * Tr2 = trains[Train2];
                Tr2->reverse();
                delFront(trains, Train1, Train2);
                Tr2->reverse();
            }
// NEW Train1 Person — oznacza iż osoba Person tworzy nowy pociąg o nazwie Train1.
// BACK Train2 Person — oznacza iż osoba Person dołącza na koniec pociągu o nazwie Train2
// FRONT Train2 Person // oznacza iż osoba Person dołącza na początek pociągu o nazwie Train2.
// PRINT Train2 // oznacza, że musisz wypisać na wyjściu opis pociągu o nazwie Train2.
// REVERSE Train2 // oznacza, iż pociąg o nazwie Train2 zawraca.
// DELFRONT Train1 Train2 // oznacza, iż pierwsza osoba z pociągu o nazwie Train2 odłącza się i tworzy samodzielnie pociąg o nazwie Train1. Jeśli była to jedyna osoba to Train2 przestaje istnieć.
// DELBACK Train2 Train1 // oznacza, iż ostatnia osoba z pociągu o nazwie Train2 odłącza się i tworzy samodzielnie pociąg o nazwie Train1. Jeśli była to jedyna osoba to Train2 przestaje istnieć.
        }
        for (auto q: trains)
            delete q.second;
    }
    

    return 0;
}