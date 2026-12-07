#include <iostream>

using namespace std;

int arr[1000001];

//int tile(int k)
//{
//	if(arr[k]!=0)
//		return arr[k];
//	
//	else
//	{
//		arr[k] = (tile(k-1)%15746 + tile(k-2)%15746) % 15746;
//		return arr[k];		
//	}
//}

int main(void)
{
	int n;
	cin >> n;
	
	arr[1] = 1;
	arr[2] = 2;
	
	for(int i = 3; i <= n; i++)
	{
		arr[i] = (arr[i-1]%15746 + arr[i-2]%15746) % 15746;
	}
	
//cout << tile(n);
	cout << arr[n];
}
