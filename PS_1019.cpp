#include <iostream>
#include <string>
#include <cmath>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;
typedef long long ll;

ll n;
ll shown[10];

string s;


int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);   

//    cin >> s;
    cin >> n;

    if(n <10)
    {
        for(int i=1; i<=n; ++i) shown[i]++;
        for(int i=0; i<=9; ++i) cout << shown[i] <<" ";
        return 0;
    }

    string s = to_string(n);
    ll len = s.length();
    

    ll k = 10;
    ll cnt = 2;
    while(k <= n*10)
    {
        ll quotient = n/k;

        for(ll i=0; i<=9; ++i)
        {
            shown[i] += (k/10) * (quotient);
        }
        ll last = n % k;
        ll boundary = last / (k/10);

        for(int i=0; i<boundary; ++i)
        {
            shown[i] += (k/10);
        }
        shown[boundary] += (last-boundary*(k/10))+1;

        k*=10;
        cnt++;
    }

    ll offset= 0;
    ll test = 1;
    for(int i=1; i<=len; ++i)
    {
        offset += test;
        test*=10;
    }
    shown[0] -= offset;

    for(auto &iter : shown)
    {
        cout << iter << " ";
    }

    return 0;
}
