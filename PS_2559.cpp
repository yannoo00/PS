#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <cmath>

using namespace std;

int n, k, sum, MAX;

int arr[100001];

int main(void)
{
	cin >> n >> k;
	
	for(int i=0; i<n; i++)
		cin >> arr[i];
	for(int i=0; i<k; i++)
		sum += arr[i];
	MAX = sum;
	
	for(int i=0; i+k<n; i++)
	{
		sum -= arr[i];
		sum += arr[i+k];
		if(sum > MAX)
			MAX = sum;
	}
	cout << MAX;
}
