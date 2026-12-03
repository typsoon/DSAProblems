#include<bits/stdc++.h>
#define dbl long double

using namespace std;

constexpr int maxn = 1e6+10;

vector<pair<int,int>> initialPos(maxn);
vector<pair<int,int>> velocityVectors(maxn);

int n;

void init(int n)
{
    for(int i = 0; i < n;i++)
    {
        cin >> initialPos[i].first >> initialPos[i].second;
        cin >> velocityVectors[i].first >> velocityVectors[i].second;
    }
}

dbl minSquareAfterTime(dbl time)
{
    dbl minX = LDBL_MAX, maxX = -LDBL_MAX;
    dbl minY = LDBL_MAX, maxY = -LDBL_MAX;

    for(int i = 0; i < n;i++)
    {
        dbl currentX = initialPos[i].first + velocityVectors[i].first * time;
        dbl currentY = initialPos[i].second + velocityVectors[i].second * time;
        
        minX = min(minX, currentX);
        maxX = max(maxX, currentX);

        minY = min(minY, currentY);
        maxY = max(maxY, currentY);
    }

    return max(maxX - minX, maxY - minY);
}

pair<dbl, dbl> answer(dbl epsilon)
{
    // ternary
    dbl lTime=0, rTime = 1e9;

    while (rTime - lTime >= epsilon*10000)
    {
        dbl leftBound = lTime + (rTime - lTime)/ 3;
        dbl rightBound = rTime - (rTime - lTime)/ 3;
    
        dbl sqLeft = minSquareAfterTime(leftBound);
        dbl sqRight = minSquareAfterTime(rightBound);

        if (sqLeft < sqRight)
            rTime = rightBound;
        else lTime = leftBound;
    }

    for(int i = 0; i < 20; i++)
    { 
        dbl leftBound = lTime + (rTime - lTime)/ 3;
        dbl rightBound = rTime - (rTime - lTime)/ 3;
    
        if (minSquareAfterTime(leftBound) < minSquareAfterTime(rightBound))
            rTime = rightBound;
        else lTime = leftBound;
    }
    
    return {minSquareAfterTime((lTime + rTime)/2), (lTime + rTime)/2};
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int z;

    cin >> z;

    while (z--)
    {
        cin >> n;

        init(n);
        pair<dbl, dbl> ans = answer(1e-10);

        cout << fixed; 
        cout << setprecision(10);
        cout << ans.first << ' ' << ans.second << '\n';    
    }
    
    return 0;
}