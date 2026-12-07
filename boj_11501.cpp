#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

long long c[1001][1001];
long long mod = 10007;

int main()
{
	/* nCk = n-1Ck + n-1Ck-1 	
	*/
	long long n, k;
	cin >> n >> k;

	c[1][1] = 1;

	for (int i = 1; i <= 1000; i++)
	{
		c[i][0] = 1;
		c[i][1] = i;
	}

	for (int i = 2; i <= 1000; i++)
	{
		for (int j = 2; j <= i; j++)
		{
			if (i == j) 
				c[i][j] = 1;
			else
			{
				c[i][j] =( c[i - 1][j] % mod + c[i - 1][j - 1] % mod ) % mod;
			}
		}
	}
	cout << c[n][k];
}
