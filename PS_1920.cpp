#include <iostream>
#include <algorithm>

using namespace std;

int arr[100000];
int t;

int main(void)
{
	ios::sync_with_stdio(false);   cin.tie(NULL);   cout.tie(NULL);
	
	
	int n; cin >> n;
	for(int i = 0; i<n;i++)
	{
		cin >> arr[i];
	}	
	
	sort(arr,arr+n);
	
	int m; cin >> m;
	
	for(int i =0; i<m; i++)
	{
		cin >> t;
		cout << binary_search(arr, arr+n, t)<<"\n";
	}
}
