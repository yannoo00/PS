#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

int arr[3][1000];
int	dp[3][1000];
int r, g, b;
int n;

int main(void)
{
	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		cin >> r >> g >> b;
		
		arr[0][i] = r;
		arr[1][i] = g;
		arr[2][i] = b;
	}
	
	int r_s , g_s, b_s;
	
	dp[0][0] = arr[0][0];
	dp[1][0] = 9999;
	dp[2][0] = 9999;
	for(int i=1; i<n; i++)
	{
		dp[0][i] = min(dp[1][i-1], dp[2][i-1])+arr[0][i];
		dp[1][i] = min(dp[0][i-1], dp[2][i-1])+arr[1][i];
		dp[2][i] = min(dp[0][i-1], dp[1][i-1])+arr[2][i];
	}
	r_s = min(dp[1][n-1], dp[2][n-1]);
	
	
	dp[0][0] = 9999;
	dp[1][0] = arr[1][0];
	dp[2][0] = 9999;
	for(int i=1; i<n; i++)
	{
		dp[0][i] = min(dp[1][i-1], dp[2][i-1])+arr[0][i];
		dp[1][i] = min(dp[0][i-1], dp[2][i-1])+arr[1][i];
		dp[2][i] = min(dp[0][i-1], dp[1][i-1])+arr[2][i];
	}
	g_s = min(dp[0][n-1], dp[2][n-1]);
	
	
	dp[0][0] = 9999;
	dp[1][0] = 9999;
	dp[2][0] = arr[2][0];
	for(int i=1; i<n; i++)
	{
		dp[0][i] = min(dp[1][i-1], dp[2][i-1])+arr[0][i];
		dp[1][i] = min(dp[0][i-1], dp[2][i-1])+arr[1][i];
		dp[2][i] = min(dp[0][i-1], dp[1][i-1])+arr[2][i];
	}
	b_s = min(dp[0][n-1], dp[1][n-1]);
	
	
	cout << min(r_s, min(g_s, b_s));

}
