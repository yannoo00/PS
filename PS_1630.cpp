#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include<cmath>
#include <queue>

using namespace std;
typedef long long ll;

ll n;
ll M = 987654321;

bool arr[1000'001];



int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n; // <=1000'000

    ll bound = sqrt(1000'000);
    for(int i=2; i<=bound; ++i)
    {
        if(!arr[i])
        {
            for(int j=i*i; j<=1000'000; j+=i)
            {
                arr[j] = true;
            }
        }
    }

    ll ans {1};
    for(ll i=2; i<=n; ++i)
    {
        if(!arr[i])
        {
            ll power = i;
            while(power<=n)
            {
                ans = (i%M * ans%M) %M;
                power *= i;
            }
        }
    }

    cout << ans;

    return 0;
}
