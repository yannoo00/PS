#include <iostream>
#include <algorithm>
#include <vector>
#include <cstdlib>
#include <cmath>

using namespace std;

long double arr[10001][2];

int main(void)
{
	int n;
	cin >> n;
	
	for(int i=1; i<=n; i++)
	{
		cin >> arr[i][0] >> arr[i][1];
	}
	
	long double sum=0;
	
	for(int i=1; i<n; i++)
	{
		sum += ((arr[i][0]*arr[i+1][1]) - (arr[i][1]*arr[i+1][0]));
	}
	sum += arr[n][0] * arr[1][1];
	sum -= arr[n][1] * arr[1][0];
	
	long double ans = abs(sum)/2;
	
	cout << fixed;
	cout.precision(1);
	cout << ans ;
}
