#include <iostream>

using namespace std;

unsigned long long k, n;
unsigned long long sum;
unsigned long long mid;
unsigned long long last;
unsigned long long arr[10000];

void BinarySearch(unsigned long long low,unsigned long long high)
{
	sum = 0;
	last = 0;
	mid = (high + low)/2;
	
	for(int i=0; i<k; i++)
	{
		sum += arr[i]/mid;
		last += arr[i] - ((arr[i]/mid) * mid);
	}
	
	if(mid <= low || low>=high)
	{
		int test=0;
		for(int i=0; i<k; i++)
		{
			test+= arr[i]/high;
		}
		if(test==n)
			cout << high;
		else
			cout<< low;
		return;
	}
	
	if(sum == n && last == 0)
	{
		cout<<mid;
		return;
	}

	else if(sum >= n)
	{
		BinarySearch(mid,high);
	}	
	else if(sum < n)
	{
		BinarySearch(low,mid);
	}
	
}

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> k >> n;
	
	int MAX=0;
	
	for(int i=0; i<k; i++)
	{
		cin >> arr[i];
		if(arr[i]>MAX)
			MAX=arr[i];
	}
	
	BinarySearch(1,MAX);
}
