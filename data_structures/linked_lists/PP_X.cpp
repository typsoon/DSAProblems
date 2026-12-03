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

    friend int CompLexicographically(player &a, player &b);
    friend int CompByPoints(player &a, player &b);
    friend class list;
};

player::player(string str, int pts){ name = str; points = pts;}

// player::player(){ name = "";}

// Zwraca 1 jezeli a > b
int CompLexicographically(player &a, player &b)
{
    return (a.name > b.name);
}

// Zwraca 1 jezeli a > b
int CompByPoints(player &a, player &b)
{
    if(a.points > b.points)
        return 1;
    
    if(a.points == b.points && a.name > b.name)
        return 1;

    return 0;
}

class list
{
private:
    player * first = nullptr;
    player * last = nullptr;
    int size = 0;
    void DelElement(player * Deleted);
    player * back(string name, int points);  // dodaje małpkę o imieniu name na koniec listy.
    player * addBefore(string name, int points, player * after);    // dodaje małpkę o imieniu name na pozycję i.
    player * FirstNotLess(player FromWhat);//, int (*compare)(player a, player b));
    // player * Adjust(player * adjusted);
    // player * FindByName(player FromWhat);
    int (*ListCompare)(player &a, player &b);

public:

    pair<bool, int> ADD(string name, int p);
    pair<bool, int> DISQ(string name, int p);
    void FIND(string name);
    pair<bool, int> CORRECT(string name, int p, bool isLexic);
    pair<bool, int> CHANGE(string name1, string name2, bool isLexic);
    void PRINT();    
    void PRINT_DESC();
    void CLEAN(bool printOK);

    list(int (*comp)(player &a, player &b));
    ~list();
};

// list Lexic;//(CompLexicographically);
// list ByPoints;//(CompByPoints);

list::list(int (*comp)(player &a, player &b)){    ListCompare = comp;}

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
player * list::back(string name, int points)
{
    player * added = new player(name, points);
    
    added->prev = last;
    added->next = nullptr;

    if(last == nullptr)
    {
        first = last = added;
        size++;
        return last;
    }

    last->next = added;
    last = added;
    size++;

    return last;
}

//  OK
player * list::addBefore(string name, int points, player * after)
{  
    if(after == nullptr)
        return back(name, points);
        
    player * added = new player(name, points);

    if(after == first)
        first = added;

    added->next = after;
    added->prev = after->prev;
    
    if(added->prev != nullptr)
        added->prev->next = added;
    
    added->next->prev = added;

    size++;

    return added;
}   

// OK
player * list::FirstNotLess(player FromWhat)//, int (*compare)(player a, player b))
{
    player * actPtr = first;

// dopoki fromwhat > *actptr
    while (actPtr != nullptr && ListCompare(FromWhat, *actPtr) > 0)
        actPtr = actPtr->next;
    
    return actPtr;
}

// player * list::Adjust(player * adjusted)
// {
//     // while(adjusted->next != nullptr && ListCompare(FromWhat))

// }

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

// bool mowi czy wstawienie mialo miejsce a int trzyma liczbe pkt przed wst (czyli 0 przy braku wstawienia)
pair<bool, int> list::ADD(string name, int p)
{
    player * found = FirstNotLess(player(name, p));

    if(found == nullptr || found->name != name)
    {
        addBefore(name, p, found)->points;
        return {true, 0};
    }
    else 
    {
        found->points += p;
        return {false, found->points - p};
    }
}

// bool mowi czy bylo usuniecie a int trzyma liczbe pkt przed usunieciem
pair<bool, int> list::DISQ(string name, int p)
{
    player * found = FirstNotLess(player(name, p));//, CompLexicographically);

    if(found != nullptr && found->name == name)
    {
        int tmp = found->points;
        DelElement(found);
        return {true, tmp};
    }
    else
    {
        cout << "ERROR " << name << "\n"; 
        return {false, -1};
    }
}

void list::FIND(string name)
{
    player * found = FirstNotLess(player(name, 0));//, CompLexicographically);
    
    if(found != nullptr && found->name == name)
        cout << found->name << " " << found->points << '\n';
    else cout << "ERROR " << name << "\n"; 
}

// bool mowi czy byl blad a int mowi jakie byly punkty gracza przed zmiana
pair<bool, int> list::CORRECT(string name, int p, bool isLexic)
{
    player * found = FirstNotLess(player(name, 0));//, CompLexicographically);

    if(found != nullptr && found->name == name)
    {
        int tmp = found->points;

        found->points = max(0, found->points + p);
        return {false, tmp};
    }
    else
    {
        cout << "ERROR " << name << '\n';
        return {true, -1};
    }
}

// bool mowi czy byl blad a int trzyma punkty name1 przed zmiana na name2
pair<bool, int> list::CHANGE(string name1, string name2, bool isLexic)
{
    player * found = FirstNotLess(player(name1, 0));//, CompLexicographically);
    player * found2 = FirstNotLess(player(name2, 0));//, CompLexicographically);

    if(found != nullptr && found->name == name1 && (found2 == nullptr || found2->name != name2))
    {
        int p = found->points;

        DelElement(found);
        addBefore(name2, p, FirstNotLess(player(name2, p)));//, CompLexicographically));

        return {false, p};
    }
    else 
    {
        cout << "ERROR " << name1 << ' ' << name2 << '\n';
        return {true, -1};
    }
}

void execute(list &Lexic, list &ByPoints, string command)
{
    if (command == "ADD")
    {
        string name;
        int p;

        cin >> name >> p;

        auto tmp = Lexic.ADD(name, p);

        if(!tmp.first)
            ByPoints.DISQ(name, tmp.second);

        ByPoints.ADD(name, tmp.second+p);

        return;
    }

    if(command == "DISQ")
    {
        string name;
        cin >> name;

        auto tmp = Lexic.DISQ(name, 0);
        
        if(tmp.first)
            ByPoints.DISQ(name, tmp.second);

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

        auto tmp = Lexic.CORRECT(name, p, 1);

        if(!tmp.first)
        {
            ByPoints.DISQ(name, tmp.second);
            ByPoints.ADD(name, max(0, tmp.second + p));
        }

        return;
    }
    
    if(command == "CHANGE")
    {
        string name1, name2;
        cin >> name1 >> name2;

        auto tmp = Lexic.CHANGE(name1, name2, 1);

        if(!tmp.first)
        {
            ByPoints.DISQ(name1, tmp.second);
            ByPoints.ADD(name2, tmp.second);
        }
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
        ByPoints.CLEAN(0);
    }

    if(command == "RANKING")
    {
        ByPoints.PRINT();
    }

    if(command == "RANKING_DESC")
    {
        ByPoints.PRINT_DESC();
    }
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
        list Lexic(CompLexicographically);
        list ByPoints(CompByPoints);

        int n;

        cin >> n;
        while (n--)
        {   
            string pomstr;
            cin >> pomstr;

            execute(Lexic, ByPoints, pomstr);
        }

        Lexic.CLEAN(0);
        ByPoints.CLEAN(0);
    }
    

    return 0;
}