#include <iostream>
#include <algorithm>

using namespace std;

int dp[21][101];
int joy[21];
int health[21];

int main(void)
{
	int n;
	cin >> n;
	
	for(int i=1; i<=n; i++)
		cin >> health[i];

	for(int i=1; i<=n; i++)
		cin >> joy[i];
	
	for(int i= 1; i<= n; i++)
	{
		for(int j= 1; j<= 100; j++)
		{
			if(health[i] >= j)
				dp[i][j] = dp[i-1][j];
			else
				dp[i][j] = max( dp[i-1][j], dp[i-1][j-health[i]]+joy[i]);
		}
	}
	
	cout << dp[n][100];
}
