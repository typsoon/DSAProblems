#include<iostream>
#include<vector>
#include<limits.h>
#include<iomanip>

using namespace std;

// long long MULTIPLIER = 5e3;
constexpr long long MULTIPLIER = 2e4;
long long maxAbsVelocity;

class cyclone
{
private:
    friend istream& operator>>(istream &stream, vector<cyclone> &cyclVect);
    pair<long long, long long> initialPos, velocityVector;
public:
    pair<long long, long long> currentPos; 

    void updatePos(long long time)  { currentPos = {initialPos.first + time*velocityVector.first, initialPos.second + time*velocityVector.second };}

    cyclone(pair<long long, long long> initialPos, pair<long long, long long> velocityVector) : initialPos(initialPos), velocityVector(velocityVector) {};
    cyclone(){};
    cyclone(const cyclone & cycl) {initialPos = cycl.initialPos; velocityVector = cycl.velocityVector;}
};

istream& operator>>(istream &stream, vector<cyclone> &cyclVect)
{
    maxAbsVelocity = 0;
    pair<long long, long long> initialPosition;
    pair<long long, long long> velocityVector;

    for (size_t i = 0; i < cyclVect.size(); i++)
    {
        cin >> initialPosition.first >> initialPosition.second;
        cin >> velocityVector.first >> velocityVector.second;

        initialPosition.first *= MULTIPLIER; initialPosition.second *= MULTIPLIER;
        maxAbsVelocity = max(maxAbsVelocity, abs(velocityVector.first));
        maxAbsVelocity = max(maxAbsVelocity, abs(velocityVector.second));

        cyclVect[i] = cyclone(initialPosition, velocityVector);
    }

    for (cyclone &cycl : cyclVect)
    {
        cycl.initialPos.first *= maxAbsVelocity;
        cycl.initialPos.second *= maxAbsVelocity;
    }

    return stream;
}


class solver
{
private:
    vector<cyclone> cyclVect;

    long long minSquareAfterTime(long long time);
public:
    solver(int n);

    pair<long double, long double> answer(); 
};

solver::solver(int n)
{
    cyclVect.resize(n);
    cin >> cyclVect;
}

long long solver::minSquareAfterTime(long long time)
{
    for(cyclone &cycl : cyclVect)
        cycl.updatePos(time);

    long long minX = LLONG_MAX, maxX = -LLONG_MAX;
    long long minY = LLONG_MAX, maxY = -LLONG_MAX;

    for(const cyclone &cycl : cyclVect)
    {
        minX = min(minX, cycl.currentPos.first);
        maxX = max(maxX, cycl.currentPos.first);

        minY = min(minY, cycl.currentPos.second);
        maxY = max(maxY, cycl.currentPos.second);
    }

    return max(maxX - minX, maxY - minY);
}

pair<long double, long double> solver::answer()
{
    // binsearch
    if (maxAbsVelocity == 0)
        return {minSquareAfterTime(0), 0};

    long long lTime=0*MULTIPLIER, rTime = 1e7*MULTIPLIER;

    long long sq = 0, sqAfterShift;

    while (rTime > lTime)
    {
        long long sTime = (lTime+rTime+1)/2;

        sq = minSquareAfterTime(sTime);
        sqAfterShift = minSquareAfterTime(sTime+1);
    
        if (sq < sqAfterShift)
            rTime = sTime-1;
        else lTime = sTime;
    }
    
    return {sq* ((long double) 1.0/(maxAbsVelocity*MULTIPLIER)), rTime* ((long double) 1.0/((maxAbsVelocity*MULTIPLIER)))};
}


int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int z;

    cin >> z;

    while (z--)
    {
        int n;

        cin >> n;

        solver S(n);
        pair<long double, long double> readyToPrint = S.answer();

        cout << fixed; 
        cout << setprecision(10);
        cout << readyToPrint.first << ' ' << readyToPrint.second << '\n';    
    }
    

    return 0;
}