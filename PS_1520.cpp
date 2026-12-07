#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n, m;
int dp[502][502];
int visited[502][502];
int arr[502][502];
int direction[4][2] = {{-1,0}, {1,0}, {0,-1}, {0,1}};

int Moving(int r, int c)
{
	if(r==n && c==m)
		return 1;
	if(visited[r][c])
		return dp[r][c];
	
	int sum=0;
	for(int i=0; i<4; i++)
	{
		if(arr[r+direction[i][0]][c+direction[i][1]] < arr[r][c])
		{
			sum += Moving(r+direction[i][0], c+direction[i][1]);
		}
	}
	
	visited[r][c] =1 ;
	return dp[r][c] = sum;
}

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> n >> m;
	
	for(int i=0; i<=501; i++)
	{
		for(int j=0; j<= 501; j++)
		{
			arr[i][j] = 99999;
		}
	}
	for(int i=1; i<=n; i++)
	{
		for(int j=1; j<=m; j++)
		{
			cin >> arr[i][j];
		}
	}	
	cout << Moving(1, 1);
