#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

int n, s;
int arr[100000];
int MIN = 987654321;
int main()
{
	cin >> n >> s;
	for (int i = 0; i < n; i++)
	{
		cin >> arr[i];
	}

	//최소길이 부분합 찾기
	//합이 S 이상
	int l { 0 }, r { 0 };
	long long result = arr[0];
	while (r<n)
	{
		if (result < s)
		{
			result += arr[++r];
		}
		else if (result >= s)
		{
			if (MIN > r - l+1)
			{
				MIN = r - l+1;
			}
			result -= arr[l++];
		}
	}

	if (MIN == 987654321)
		cout << 0;
	else
		cout << MIN;

}
