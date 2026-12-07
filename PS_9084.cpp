#include <iostream>
#include <string.h>
#include <queue>
#include <vector>

using namespace std;

int n, m, t;
int coin[20];
int dp[10001];

int main()
{  
	 cin >> t;
	 for(int test=0; test<t; test++)
	 {
	 for(int i=0; i<10001; i++) dp[i] = 0;
	 dp[0] = 1;
	 cin >> n;
	 for(int i=0; i<n; i++)
	 {
	 cin >> coin[i];
	 }
	 cin >> m;
	 
	 for(int i=0; i<n; i++)
	 {
	 for(int j=coin[i]; j<=m; j++)
	 {
	 dp[j] += dp[j - coin[i]];
	 }
	 }

	 cout << dp[m] << endl;
	 }
}
