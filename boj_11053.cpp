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
	
	int sum[n] = {};
	sum[0]=1;
	
	for(int i = 1; i<n; i++)
	{
		int max = 0;
		for(int j = i-1; j>=0; j--)
		{
			if(arr[j]<arr[i] && sum[j]>max)
			{
				max = sum[j];
			}
			sum[i] = 1 + max;
		}
	}
	
	int ans = 0; 
	
	for(int i= 0; i<n; i++)
	{
		if(sum[i]>ans)
			ans=sum[i];
	}
	
	cout << ans;
}
