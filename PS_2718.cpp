#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int t, n;

int dp[11000000][3];

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> t;
		
	dp[0][0] = 1; dp[1][0] = 1; dp[2][0] = 5;

	dp[0][1] = 1; dp[1][1] = 2; dp[2][1] = dp[2][0] + dp[1][1];
	dp[0][2] = 1; dp[1][2] = 1; dp[2][2] = dp[2][0] + 1;

	for(int j = 3; j<=10000000; j++)
	{
		dp[j][0] = dp[j-2][2] + dp[j-2][1]*2 + dp[j-2][0] + dp[j-1][0];
	
		dp[j][1] = dp[j][0] + dp[j-1][1];
		dp[j][2] = dp[j][0] + dp[j-2][2];
	}
	
	for(int i=0; i<t; i++)
	{
		cin >> n;
		
		cout << dp[n][0] << "\n";
	}
}
