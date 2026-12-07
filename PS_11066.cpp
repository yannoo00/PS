#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int file[501]; // idx, r c
long long dp[501][501];
long long sum[501][501];
int n;

int main(void)
{
	int t;
	cin >> t;
	for(int test=0; test<t; test++)
	{
		cin >> n;

		for(int i=1; i<=n; i++)
		{
			cin >> file[i];
		}
		for(int i=1; i<=n; i++)
		{
			dp[i][i] = file[i];

			dp[i][i+1] = file[i] + file[i+1]; //i부터 i+1까지 더하는 비용의 최솟값 => 그냥 둘이 더하기
			sum[i][i+1] = dp[i][i+1];
		}	

		for(int i=2; i<=n-1; i++)
		{
			for(int j=1; j+i<=n; j++)
			{
				dp[j][i+j] = 9999999999;
				sum[j][i+j] = 9999999999;
				for(int k=j; k<j+i; k++)
				{
					dp[j][i+j] = min(dp[j][i+j], dp[j][k] + dp[k+1][j+i] );

					sum[j][i+j] = min(sum[j][i+j], sum[j][k] + sum[k+1][j+i] + dp[j][i+j]);
				}

			}
		}
		cout << sum[1][n] << "\n";		
	}
	
	

}
