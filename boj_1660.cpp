#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

int n;
int dp[300001];



int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    int add = 3;
    int cur = 1;
    int k = 3;
    //최소 사면체 1개 만들 수 있는 경우 미리 계산
    vector<int> tri;
    int idx {0};
    while(cur <= n)
    {
        tri.push_back(cur);

        cur += add;
        add += k++;
    }

    int len = tri.size();
    for(int i=1; i<=n; ++i)
    {
        dp[i] = i;
    }

    for(int i=1; i<len; ++i)
    {
        for(int j=1; j<=n; ++j)
        {
            int weight = tri[i];
            if(j < weight) 
                continue;
            else 
                dp[j] = min(dp[j], dp[j-weight]+1);
        }
    }

    cout << dp[n];

    return 0;
}
