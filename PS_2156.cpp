#include <iostream>
#include <algorithm>

using namespace std;

int arr[10000];
int sum[3][10000];

int main(void)
{
	int n;
	cin >> n;
	

	for(int i = 0; i< n; i++)
	{
		cin >> arr[i];
	}
	
	sum[0][0] = arr[0]; //이어짐
	sum[1][0] = arr[0]; //한 칸 뜀
	sum[2][0] = arr[0]; // 두 칸 뜀
	
	if(n > 1)
	{
		sum[0][1] = arr[0] +arr[1];
		sum[1][1] = arr[1];
		sum[2][1] = arr[1];
	}
	
	if(n > 2)
	{
		sum[0][2] = arr[1]+arr[2];
		sum[1][2] = arr[0]+arr[2];
		sum[2][2] = arr[0]+arr[2];	
	}
	
	if(n > 3)
	{
		sum[0][3] = sum[1][2] + arr[3];
		sum[1][3] = sum[0][1] + arr[3];
		sum[2][3] = sum[0][1] + arr[3];
	}
		
	if(n > 4)
	{
		sum[0][4] =	arr[0] + arr[1] + arr[3] + arr[4];
		sum[1][4] = max(sum[0][2], sum[1][2]) + arr[4];
		sum[2][4] = arr[0] + arr[1] + arr[4];	
	}
		
	for(int i = 5; i<n; i++)
	{
		sum[0][i] = arr[i] + max(sum[1][i-1], sum[2][i-1]);
		sum[1][i] = arr[i] + max(max(sum[1][i-2],sum[2][i-2]), sum[0][i-2]);
		sum[2][i] = arr[i] + max(max(sum[1][i-3],sum[2][i-3]), sum[0][i-3]);
	}
	
	int max = 0; 
	int temp = 0;
	
	temp = sum[0][n-1];
	if(temp > max)
		max = temp;
	temp = sum[1][n-1];
	if(temp > max)
		max = temp;
	temp = sum[2][n-1];
	if(temp > max)
		max = temp;
	temp = sum[0][n-2];
	if(temp > max)
		max = temp;
	temp = sum[1][n-2];
	if(temp > max)
		max = temp;	
	temp = sum[2][n-2];
	if(temp > max)
		max = temp;	
	
	cout << max;
}
