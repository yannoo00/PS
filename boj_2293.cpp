#include <iostream>
#include <algorithm>

using namespace std;

int dp[10001];

int coin[101];

int main(void)
{
	int n, k;
	cin >> n >> k;
	
	for(int i=1; i<=n; i++)
		cin >> coin[i];
	
	for(int i= 1; i<=n; i++)
	{
		for(int j= 1; j<=k; j++)
		{
			if(coin[i] <= j)
			{
				if(coin[i] == j)
					dp[j]++;
				else
				{
					dp[j] += dp[j-coin[i]];	
				}
			}
			
		}
	}
	
	cout << dp[k];
}
