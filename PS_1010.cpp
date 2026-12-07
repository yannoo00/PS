#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n, k;
long long c[31][31];

int main()
{
	for (int i = 1; i <= 30; i++)
	{
		c[i][0] = 1;
		c[i][1] = i;
	}
	for (int i = 2; i <= 30; i++)
	{
		for (int j = 2; j <= i; j++)
		{
			c[i][j] = c[i - 1][j] + c[i - 1][j - 1];
		}
	}

	int T;
	cin >> T;

	int n, m;
	for (int t = 0; t < T; t++)
	{
		cin >> n >> m;

		cout << c[m][n] << "\n";
	}

}
