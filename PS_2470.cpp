#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

int n;
long long int arr[100000];
long long int finest = 199999999999999999;
long long int sum;

int main(void)
{
	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		cin >> arr[i];
	}
	
	sort(arr, arr+n);
	
	int left = 0, right = n-1;
	int ansLeft, ansRight;
	
	while(left<right)
	{
		sum = arr[left]+arr[right];	
		
		if(abs(sum) < finest)
		{
			finest = abs(sum);
			ansLeft = left;
			ansRight = right;
		}
		
		if(sum == 0)
		{
			cout << arr[left] << " " << arr[right];
			return 0;
		}
		if(sum > 0)
		{
			right--;
		}
		if(sum < 0)
		{
			left++;
		}
	}
	cout << arr[ansLeft] << " " << arr[ansRight] ;
}
