#include <iostream>
#include <algorithm>

using namespace std;

int main(void)
{
	int n;
	cin >> n;
	
	int arr[1000] = {};
	for(int i=0;i <n; i++)
	{
		cin >> arr[i];
	}
	sort(arr, arr+n);
	
	int sum = 0;
	int gross = 0;
	for(int i=  0; i< n; i++)
	{
		sum = sum + arr[i];
		gross = gross + sum;
	}
	
	cout << gross;
}
