#include<iostream>

using namespace std;

int z;
int a,b;

int NWDit(int a, int b)
{
    if(a > b)
        swap(a,b);

    int iledwojek = 0;;

    while(a)
    {
        if(a & 1)
        {
            if(b & 1)
                b = ((b-a) >> 1);
            else
                b = b >> 1;

            if(a > b)
                swap(a,b);
        }
        else if(b & 1)
            a = a >> 1;
        else
        {
            iledwojek++;
            a = a >> 1;
            b = b >> 1;
        }
    }

    return b << iledwojek;
}

int NWDrek(int a, int b, int iledwojek)
{
    if(a > b)
        swap(a,b);

    if(!a)
        return b << iledwojek;

    if(a & 1)
    {
        if(b & 1)
            return NWDrek(a, (b-a) >> 1, iledwojek);
        else
            return NWDrek(a, b >> 1, iledwojek);
    }
    else if(b & 1)
        return NWDrek(a >> 1, b, iledwojek);
    else
        return NWDrek(a >> 1, b >> 1, iledwojek+1);
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    cin >> z;

    while (z--)
    {
        cin >> a >> b;

        // cout << NWDit(a,b) << '\n';
        cout << NWDrek(a,b, 0) << '\n';
    }
    


    return 0;
}