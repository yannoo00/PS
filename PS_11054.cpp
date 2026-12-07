#include <iostream>
#include <algorithm>

using namespace std;

int main(void)
{
	int n;
	cin >> n;
	
	int arr[1000] = {};
	for(int i=0; i<n; i++)
		cin >> arr[i];
	
	int sum[2][1000] = {};
	
	sum[0][0]=1; 
	
	for(int i = 1; i<n; i++)
	{
		int max = 0;
		for(int j = i-1; j>=0; j--)
		{
			if(arr[j]<arr[i] && sum[0][j] > max)
			{
				max = sum[0][j];
			}
			sum[0][i] = 1 + max;
		}
	}	
	
	sum[1][n-1]=1;
	
	for(int i = n-2; i>=0; i--)
	{
		int descending = 0;
		for(int j = i+1; j<n; j++)
		{
			if(arr[j]<arr[i] && sum[1][j] > descending)
			{
				descending = sum[1][j];
			}
			sum[1][i] = 1+descending;
		}
	}
	
	int ans = 0;
	

	
	for(int i = 0; i<n; i++)
	{
		if(sum[0][i] + sum[1][i] > ans)
			ans = sum[0][i] + sum[1][i];
	}
	
	cout << ans-1;
	
}
