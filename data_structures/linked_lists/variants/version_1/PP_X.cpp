#include<iostream>

using namespace std;

class player
{   
private:
    string name;
    player * next;
    player * prev;
    int points;

public:

    // player();
    player(string str, int pts);

    friend int CompLexicographically(player a, player b);
    friend int CompByPoints(player a, player b);
    friend class list;
};

player::player(string str, int pts){ name = str; points = pts;}

// player::player(){ name = "";}

// Zwraca 1 jezeli a > b
int CompLexicographically(player a, player b)
{
    return (a.name > b.name);
}

// Zwraca 1 jezeli a > b
// int CompByPoints(player a, player b)
// {
//     if(a.points > b.points)
//         return 1;
    
//     if(a.points == b.points && a.name > b.name)
//         return 1;

//     return 0;
// }

class list
{
private:
    player * first = nullptr;
    player * last = nullptr;
    int size = 0;
    void DelElement(player * Deleted);
    void back(string name, int points);  // dodaje małpkę o imieniu name na koniec listy.
    void addBefore(string name, int points, player * after);    // dodaje małpkę o imieniu name na pozycję i.
    player * FirstNotLess(player FromWhat, int (*compare)(player a, player b));

public:

    void ADD(string name, int p);
    void DISQ(string name);
    void FIND(string name);
    void CORRECT(string name, int p);
    void CHANGE(string name1, string name2);
    void PRINT();    
    void PRINT_DESC();
    void CLEAN(bool printOK);

    ~list();
};

// list::list(int (*comp)(player a, player b)){    compare = comp;}

list::~list(){  CLEAN(0);}

// OK
void list::DelElement(player * Deleted)
{
    if(Deleted == first)
        first = Deleted->next;
    
    if(Deleted == last)
        last = Deleted->prev;

    if(Deleted->prev != nullptr)
        Deleted->prev->next = Deleted->next;
    
    if (Deleted->next != nullptr)
        Deleted->next->prev = Deleted->prev;
    
    delete Deleted;
    
    size--;
}

//  dodaje małpkę o imieniu name na koniec listy. OK
void list::back(string name, int points)
{
    player * added = new player(name, points);
    
    added->prev = last;
    added->next = nullptr;

    if(last == nullptr)
    {
        first = last = added;
        size++;
        return;
    }

    last->next = added;
    last = added;
    size++;
}

//  OK
void list::addBefore(string name, int points, player * after)
{  
    if(after == nullptr)
    {
        back(name, points);
        return;
    }
    
    player * added = new player(name, points);

    if(after == first)
        first = added;

    added->next = after;
    added->prev = after->prev;
    
    if(added->prev != nullptr)
        added->prev->next = added;
    
    added->next->prev = added;

    size++;
}   

// OK
player * list::FirstNotLess(player FromWhat, int (*compare)(player a, player b))
{
    player * actPtr = first;

// dopoki fromwhat > *actptr
    while (actPtr != nullptr && compare(FromWhat, *actPtr) > 0)
        actPtr = actPtr->next;
    
    return actPtr;
}


//  wypisuje imiona małpek w jednej linii oddzielone spacjami. OK
void list::PRINT()
{
    if(first == nullptr)
        cout << "EMPTY\n";

    player * actPtr = first;

    while (actPtr != nullptr)
    {
        cout << actPtr->name << ' ' << actPtr->points << '\n';
        actPtr = actPtr->next;
    }
    
    // cout << '\n';
}

void list::PRINT_DESC()
{
    if(last == nullptr)
        cout << "EMPTY\n";

    player * actPtr = last;
    
    while (actPtr != nullptr)
    {
        cout << actPtr->name << ' ' << actPtr->points << '\n';
        actPtr = actPtr->prev;
    }

    // cout << '\n';
}

//  usuwa elementy listy. OK
void list::CLEAN(bool printOK)
{
    while (first != nullptr)
        DelElement(first);
    last = nullptr;

    if(printOK)
        cout << "CLEAN OK\n";
}

void list::ADD(string name, int p)
{
    player * found = FirstNotLess(player(name, p), CompLexicographically);

    if(found == nullptr || found->name != name)
        addBefore(name, p, found);
    else found->points += p;

    return;
}


void list::DISQ(string name)
{
    player * found = FirstNotLess(player(name, 0), CompLexicographically);

    if(found != nullptr && found->name == name)
        DelElement(found);
    else cout << "ERROR " << name << "\n"; 
}

void list::FIND(string name)
{
    player * found = FirstNotLess(player(name, 0), CompLexicographically);
    
    if(found != nullptr && found->name == name)
        cout << found->name << " " << found->points << '\n';
    else cout << "ERROR " << name << "\n"; 
}

void list::CORRECT(string name, int p)
{
    player * found = FirstNotLess(player(name, 0), CompLexicographically);

    if(found != nullptr && found->name == name)
    {
        found->points = max(0, found->points + p);
    }
    else cout << "ERROR " << name << '\n';
}

void list::CHANGE(string name, string name2)
{
    // if(name == name2)
    //     return;

    player * found = FirstNotLess(player(name, 0), CompLexicographically);
    player * found2 = FirstNotLess(player(name2, 0), CompLexicographically);

    if(found != nullptr && found->name == name && (found2 == nullptr || found2->name != name2))
    {
        int p = found->points;

        DelElement(found);
        addBefore(name2, p, FirstNotLess(player(name2, p), CompLexicographically));
    }
    else cout << "ERROR " << name << ' ' << name2 << '\n';
}

void execute(list &Lexic, string command)
{
    if (command == "ADD")
    {
        string name;
        int p;

        cin >> name >> p;
        Lexic.ADD(name, p);
        return;
    }

    if(command == "DISQ")
    {
        string name;
        cin >> name;

        Lexic.DISQ(name);
        return;
    }

    if(command == "FIND")
    {
        string name;
        cin >> name;

        Lexic.FIND(name);
        return;
    }

    if(command == "CORRECT")
    {
        string name;
        int p;
        cin >> name >> p;

        Lexic.CORRECT(name, p);
        return;
    }

    if(command == "CHANGE")
    {
        string name1, name2;
        cin >> name1 >> name2;
        
        Lexic.CHANGE(name1, name2);
        return;
    }

    if(command == "PRINT")
    {
        Lexic.PRINT();
        return;
    }

    if(command == "PRINT_DESC")
    {
        Lexic.PRINT_DESC();
        return;
    }

    if(command == "CLEAN")
    {
        Lexic.CLEAN(1);
    }

    // if(command == "RANKING")
    // {
    //     ByPoints.PRINT();
    // }

    // if(command == "RANKING_DESC")
    // {
    //     ByPoints.PRINT_DESC();
    // }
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
        list Lexic;//(CompLexicographically);
        list ByPoints;//(CompByPoints);
        int n;

        cin >> n;
        while (n--)
        {   
            string pomstr;
            cin >> pomstr;

            execute(Lexic, pomstr);
        }
    }
    

    return 0;
}