#include <iostream>
#include <algorithm>

using namespace std;

int arr[301];
int sum[2][301];

int main(void)
{
	int n; cin >> n;
	
	for(int i= 0; i< n; i++)
		cin >> arr[i];
	
	sum[0][0] = arr[0]; sum[1][0] = arr[0];
	sum[0][1] = arr[1]; sum[1][1] = arr[0]+arr[1];
	
	for(int i=2; i<n; i++)
	{
		sum[0][i] = arr[i] + max(sum[0][i-2],sum[1][i-2]);
		sum[1][i] = arr[i] + sum[0][i-1];
	}
	
	cout<<max(sum[0][n-1], sum[1][n-1]);
}
