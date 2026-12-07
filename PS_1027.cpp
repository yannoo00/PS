#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

int n, MAX;
double arr[51];
bool memory[51][51];
int ans[51];

/*
from에서 to가 보이는지 검사 
*/
bool Watchable(int from, int to)
{
    if(from > to) swap(from, to);

    double w = to - from;
    double h = arr[to] - arr[from];
    double gradient = h/w;

    for(int i=from+1; i<to; ++i)
    {
        double cand = (arr[i] - arr[from])/(double)(i - from);

        if(cand >= gradient) return false;
    }

    return true;
}



int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    for(int i=1; i<=n; ++i)
    {
        cin >> arr[i];
    }

    //모든 빌딩에 대해서
    for(int i=1; i<=n; ++i)
    {
        //다른 모든 빌딩에 대해 
        for(int j=1; j<=n; ++j)
        {
            if(i == j ) continue;

            //선분으로 이었을 때 보이는지 검사
            if(memory[i][j] || Watchable(i, j))
            {
                ans[i] ++;
                memory[i][j] = true;
                memory[j][i] = true;
            }
        }
    }

    cout << *max_element(ans+1, ans+n+1);

    return 0;
}
