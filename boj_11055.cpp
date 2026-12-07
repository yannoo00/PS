#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n;
int arr[1001];
int dp[1001];

int main(void)
{
	cin >> n;
	
	int MAX = 0;
	
	for(int i=1; i<=n; i++)
	{
		cin >> arr[i];
		
		for(int j=i-1; j>=0; j--)
		{
			if(arr[j]<arr[i] && dp[j]>dp[i])
			{
				dp[i] = dp[j];
			}
		}
		dp[i] += arr[i];
		MAX = max(MAX, dp[i]);		
	}
	cout << MAX;
}
