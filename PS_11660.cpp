#include <iostream>

using namespace std;

int x1,x2,y1,y2;
int n, m;
int arr[1025][1025];
int dp[1025][1025];
int sum = 0;

int main(void)
{
	ios_base::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> n >> m;
	
	for(int i=1; i<=n; i++)
	{
		for(int j= 1; j<=n; j++)
		{
			cin >> arr[i][j];
		}
	}
	
	
	
	for(int i=1; i<=n; i++)
	{
		dp[i][1] = arr[i][1];
		
		for(int j = 2; j<=n; j++)
			dp[i][j] = dp[i][j-1] + arr[i][j];	
	}
	
	for(int i=0; i<m; i++)
	{
		cin >> x1 >> y1 >> x2 >> y2; //x는 행 y는 열
	
		for(int i = x1; i<=x2; i++)
		{
			 sum += dp[i][y2] - dp[i][y1-1];
		}
	
		cout << sum << "\n";
		sum = 0;
	}
}
