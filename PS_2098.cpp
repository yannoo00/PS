#include <iostream>
#include <algorithm>

using namespace std;

int n;
int w[16][16];
int MIN = 1999999999;
int dp[16][1<<16];

int Search(int here, int visited)
{
	if((1<<n)-1 == visited)
	{
		if(!w[here][0])
		{
			return dp[here][visited] = 1999999999;
		}
		return dp[here][visited] = w[here][0];
	}
	if(dp[here][visited]>0)
	{
		return dp[here][visited];
	}
	
	int cand=0;	
	dp[here][visited]= 1999999999;
	for(int next=0; next<n; next++)
	{
		if((visited & (1<<next)) || !w[here][next])
			continue;
	
		cand = w[here][next] + Search(next, visited+(1<<next));
		dp[here][visited] = min(dp[here][visited], cand);
	}
	return dp[here][visited];
}

int main(void)
{
	cin >> n;
	for(int i=0; i<16; i++)
	{
		for(int j=0; j<(1<<16); j++)
			dp[i][j] = -1;
	}
	
	for(int i=0; i<n; i++)
	{
		for(int j=0; j<n; j++) 
		{
			cin >> w[i][j];
		}
	}
		
	MIN = min(MIN, Search(0, 1<<0));	
	cout << MIN;
}
