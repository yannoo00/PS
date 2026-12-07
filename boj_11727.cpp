#include <iostream>
#include <algorithm>

using namespace std;

int main(void)
{
	int n;
	
	cin >> n;
	
	int arr[1001] = {};
	arr[1] = 1;
	arr[2] = 3;
	
	
	for(int i= 3; i<=n; i ++)
	{
		arr[i] = (arr[i-1]%10007 + arr[i-2]*2%10007)%10007;
	}
	
	cout << arr[n];	
}
