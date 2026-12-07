#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

long long int n, k;

int main(void)
{
	cin >> n >> k;
	
	long long int high = k+1;
	long long int low = 1;
	long long int mid;
	long long int cnt= 0;
	
	while(low <= high)
	{
		cnt = 0;
		mid = (low + high)/2;
		
		for(long long int i=1; i<=n; i++)
		{
			cnt += min(mid/i, n);
			// if(mid % i == 0)
			// 	cnt --;
		}
		
		if(cnt >= k)
		{
			high = mid-1;
		}
		if(cnt < k)
		{
			low = mid+1;
		}
	}
	cout << low;
}
