#include<iostream>
#include<vector>
#include<float.h>
#include<iomanip>

using namespace std;

class cyclone
{
private:
    pair<long double, long double> initialPos, velocityVector;
public:
    pair<long double, long double> currentPos; 

    void updatePos(long double time) 
    {
        currentPos = {initialPos.first + time*velocityVector.first, initialPos.second + time*velocityVector.second };
    }

    cyclone(pair<long double, long double> initialPos, pair<long double, long double> velocityVector) : initialPos(initialPos), velocityVector(velocityVector) {};
    cyclone(){};
    cyclone(const cyclone & cycl) {initialPos = cycl.initialPos; velocityVector = cycl.velocityVector;}
};

istream& operator>>(istream &stream, vector<cyclone> &cyclVect)
{
    pair<long double, long double> initialPos;
    pair<long double, long double> velocityVector;
    
    for (size_t i = 0; i < cyclVect.size(); i++)
    {
        cin >> initialPos.first >> initialPos.second;
        cin >> velocityVector.first >> velocityVector.second;

        cyclVect[i] = cyclone(initialPos, velocityVector);
    }

    return stream;
}


class solver
{
private:
    vector<cyclone> cyclVect;

    long double minSquareAfterTime(long double time);
public:
    solver(int n);

    pair<long double, long double> answer(long double epsilon); 
};

solver::solver(int n)
{
    cyclVect.resize(n);
    cin >> cyclVect;
}

long double solver::minSquareAfterTime(long double time)
{
    for(cyclone &cycl : cyclVect)
        cycl.updatePos(time);

    class minMax
    {
    private:
        long double minX = LDBL_MAX, maxX = 0;
        long double minY = LDBL_MAX, maxY = 0;
    public:
        void operator()(const cyclone &cycl)
        {
            minX = min(minX, cycl.currentPos.first);
            maxX = max(maxX, cycl.currentPos.first);

            minY = min(minY, cycl.currentPos.second);
            maxY = max(maxY, cycl.currentPos.second);
        }

        pair<long double, long double> amplitudes() {return {maxX - minX, maxY - minY};}
    }minAndMax;


    for(const cyclone &cycl : cyclVect)
        minAndMax(cycl);

    auto amps = minAndMax.amplitudes();
    return max(amps.first, amps.second);
}

pair<long double, long double> solver::answer(long double epsilon)
{
    // binsearch
    double lTime=0, rTime = 1e9;

    while (rTime - lTime >= epsilon*100)
    {
        double leftBound = lTime + (rTime - lTime)/ 3;
        double rightBound = rTime - (rTime - lTime)/ 3;
    
        if (minSquareAfterTime(leftBound) < minSquareAfterTime(rightBound))
        // if (minSquareAfterTime(sTime) < minSquareAfterTime(sTime+epsilon/2))
            rTime = rightBound;
        else lTime = leftBound;
    }

    for(int i = 0; i < 200; i++)
    {
        double leftBound = lTime + (rTime - lTime)/ 3;
        double rightBound = rTime - (rTime - lTime)/ 3;
    
        if (minSquareAfterTime(leftBound) < minSquareAfterTime(rightBound))
        // if (minSquareAfterTime(sTime) < minSquareAfterTime(sTime+epsilon/2))
            rTime = rightBound;
        else lTime = leftBound;
    }
    
    return {minSquareAfterTime((lTime + rTime)/2), (lTime + rTime)/2};
}


int main()
{
    int z;

    cin >> z;

    while (z--)
    {
        int n;

        cin >> n;

        solver S(n);
        pair<long double, long double> ans = S.answer(1e-7);

        cout << fixed; 
        cout << setprecision(10);
        cout << ans.first << ' ' << ans.second << '\n';    
    }
    

    return 0;
}