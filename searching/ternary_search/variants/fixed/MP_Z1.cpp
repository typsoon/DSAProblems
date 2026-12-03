#include<iostream>
#include<vector>
#include<float.h>
#include<iomanip>
#include<math.h>

using namespace std;

class cyclone
{
private:
    pair<double, double> initialPos, velocityVector;
public:
    pair<double, double> currentPos;

    void updatePos(double time)  { currentPos = {initialPos.first + time*velocityVector.first, initialPos.second + time*velocityVector.second };}

    cyclone(pair<int, int> initialPos, pair<int, int> velocityVector) : initialPos(initialPos), velocityVector(velocityVector) {};
    cyclone(){};
    cyclone(const cyclone & cycl) {initialPos = cycl.initialPos; velocityVector = cycl.velocityVector;}
};

istream& operator>>(istream &stream, vector<cyclone> &cyclVect)
{
    pair<int, int> initialPos;
    pair<int, int> velocityVector;
    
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

    double minSquareAfterTime(double time);
public:
    solver(int n);

    pair<double, double> answer(double epsilon); 
};

solver::solver(int n)
{
    cyclVect.resize(n);
    cin >> cyclVect;
}

double solver::minSquareAfterTime(double time)
{
    for(cyclone &cycl : cyclVect)
        cycl.updatePos(time);

    double minX = LDBL_MAX, maxX = -LDBL_MAX;
    double minY = LDBL_MAX, maxY = -LDBL_MAX;

    for(const cyclone &cycl : cyclVect)
    {
        minX = min(minX, cycl.currentPos.first);
        maxX = max(maxX, cycl.currentPos.first);

        minY = min(minY, cycl.currentPos.second);
        maxY = max(maxY, cycl.currentPos.second);
    }

    return max(maxX - minX, maxY - minY);
}

pair<double, double> solver::answer(double epsilon)
{
    // ternary
    double lTime=0, rTime = 1e9;

    while (rTime - lTime >= epsilon)
    {
        double leftBound = lTime + (rTime - lTime)/ 3;
        double rightBound = rTime - (rTime - lTime)/ 3;
    
        if (minSquareAfterTime(leftBound) < minSquareAfterTime(rightBound))
        // if (minSquareAfterTime(sTime) < minSquareAfterTime(sTime+epsilon/2))
            rTime = rightBound;
        else lTime = leftBound;
    }

    // for(int i = 0; i < 200; i++)
    // {
    //     double leftBound = lTime + (rTime - lTime)/ 3;
    //     double rightBound = rTime - (rTime - lTime)/ 3;
    
    //     if (minSquareAfterTime(leftBound) < minSquareAfterTime(rightBound))
    //     // if (minSquareAfterTime(sTime) < minSquareAfterTime(sTime+epsilon/2))
    //         rTime = rightBound;
    //     else lTime = leftBound;
    // }
    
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
        int n;

        cin >> n;

        solver S(n);
        pair<double, double> ans = S.answer(1e-10);

        cout << fixed; 
        cout << setprecision(10);
        cout << ans.first << ' ' << ans.second << '\n';    
    }
    

    return 0;
}