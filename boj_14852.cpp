#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n;
int M = 1000000007;
long long int dp[1000001][2];

long long int Tile(int w, bool p)
{	
	if(dp[w][p] != 0)
		return dp[w][p];
	
	if(w == 0)
		return dp[w][p] = 1;
	
	if(p)
	{
		return dp[w][p] = (Tile(w, false)%M + Tile(w-1, true)%M) % M;
	}
	else
	{

		if(w==1)
			return dp[w][p] = 2;
		
		return dp[w][p] = ((Tile(w-1, false)%M+Tile(w-1, false)%M)%M + Tile(w-2, false)%M + (Tile(w-2, true)%M + Tile(w-2, true)%M)%M) % M;
	}
}

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> n ;
	dp[0][1] = 1; dp[0][0] = 1; dp[1][1] = 3; dp[1][0] = 2;
	
	for(int i = 2; i<= n; i++)
	{
		dp[i][0] = (dp[i-1][0]*2 + dp[i-2][0] + dp[i-2][1] + dp[i-2][1])%M;
		dp[i][1] = (dp[i][0] + dp[i-1][1])%M;
	}
	
	cout << dp[n][0];
}
