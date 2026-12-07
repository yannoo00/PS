#include <iostream>
#include <algorithm>

using namespace std;

int dp[100001];

int main(void)
{
	ios::sync_with_stdio(false);  cin.tie(NULL);
		
	int n, m;
	cin >> n >> m ;
	
	int arr[100001] = {};
	
	
	for(int i=1;i<=n;i++)
	{
		cin >> arr[i];
	}
	
	dp[1] = arr[1];
	for(int i=2; i<=n; i++)
	{
		dp[i] = dp[i-1]+arr[i];
	}
	
	int a, b;
	for(int i= 0; i<m; i++)
	{
		cin >> a >> b;
		
		if(a == 1)
		{
			cout << dp[b]<<"\n";
		}	
			
		else
		{
			cout << dp[b]-dp[a-1]<<"\n";
		}		
	}
	
}
