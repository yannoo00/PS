#include <iostream>
#include <algorithm>
using namespace std;

int n, m, ans;
int arr[10000];
long long sum[10000];

int main()
{
	cin.tie(NULL);
	ios::sync_with_stdio(false);

	cin >> n >> m;
	int tmp{ 0 };
	for (int i = 0; i < n; i++)
	{
		cin >> arr[i];
	}

	int start{ 0 }, end{ 0 };
	int result = arr[0];

	while (end < n)
	{
		if (result < m)
		{
			end++;
			result += arr[end];
		}
		else if (result == m)
		{
			ans++;
			
			result -= arr[start];
	 start++;
		}
		else if (result > m)
		{
			result -= arr[start];
			start++;
		}
	}

	cout << ans;

}
