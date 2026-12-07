#include <iostream>
#include <algorithm>

using namespace std;

int main(void)
{
	int t;
	cin >> t;
	
	int n;
	
	int arr[11] = {};
	
	arr[0] = 1;
	arr[1] = 2;
	arr[2] = 4;
	arr[3] = 7;
	
	for(int i= 4; i<11; i++)
	{
		arr[i] = arr[i-1] + arr[i-2] + arr[i-3];
	}
	
	for(int i = 0; i<t; i++)
	{
		cin >> n;
		
		cout << arr[n-1]<<"\n";
	}
	
}
