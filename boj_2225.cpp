#include <iostream>
#include <algorithm>
#include <string.h>

using namespace std;


int n, k;
int dp[201][201];

const int mod = 1000'000'000;


int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k;
    
    /*
    0부터 n까지의 정수 k개를 더해서 합이 n이 되는 경우의 수 
    일단 정수 k개를 세팅하고 줄세우는 경우의 수 
    */

    for(int i=0; i<=n; ++i)
    {
        dp[1][i] = 1;
    }

    for(int i=2; i<=k; ++i) //i번째 숫자 선택했더니
    {
        for(int j=0; j<=n; ++j) //j가 남은 상황
        {
            for(int cand = n; cand >=j; --cand)
            {
                dp[i][j] = (dp[i][j] + dp[i-1][cand])%mod;
            }
        }
    }

    cout << dp[k][0];

    return 0;
}
