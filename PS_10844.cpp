#include <iostream>
#include <algorithm>

using namespace std;

int arr[101][10];
int k = 1000000000;

int main(void)
{
	
	int n;
	cin >> n;
	
	for(int i= 1; i<10; i++)
	{
		arr[1][i] = 1;	
	}

	for(int i=2; i<=n; i++)
	{
		for(int j= 0; j<10; j++)
		{
			if(j==0)
				arr[i][j] = arr[i-1][1] %k;
					
			else if(j==9)
				arr[i][j] = arr[i-1][8] %k;
			
			else
				arr[i][j] = (arr[i-1][j-1]%k + arr[i-1][j+1]%k) % k ;
		}
	}
	
	long long sum = 0;
	
	for(int i= 0; i< 10; i++)
		sum += arr[n][i];
	
	sum = sum%k;
	
	cout << sum;
}
