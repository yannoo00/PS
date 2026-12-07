#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>
#include <string>

using namespace std;

int n;
int arr[25][25];
int team[25][25];
int visited[25][25];
int ans[626];

int num = 1;

void DFS(int row, int col)
{
	visited[row][col] = 1;
	team[row][col] = num;
	ans[num]++;
	
	if(row+1<n && !visited[row+1][col] && arr[row+1][col])
		DFS(row+1, col);
	if(col+1<n && !visited[row][col+1] && arr[row][col+1])
		DFS(row, col+1);
	if(row-1>=0 && !visited[row-1][col] && arr[row-1][col])
		DFS(row-1, col);
	if(col-1>=0 && !visited[row][col-1] && arr[row][col-1])
		DFS(row, col-1);
}

int main(void)
{
	cin >> n;
	string s;
	
	for(int i=0; i<n; i++)
	{
		cin >> s;
		
		for(int j=0; j<n; j++)
		{
			arr[i][j] = s[j]-'0';
		}
	}
	
	for(int i=0; i<n; i++)
	{
		for(int j=0; j<n; j++)
		{
			if(!visited[i][j] && arr[i][j])
			{
				DFS(i,j);
				num++;	
			}
		}
	}

	cout << num-1 << endl;
	sort( ans, ans+n*n );
	
	for(int i=0; i<=n*n; i++)
	{
		if(ans[i] > 0)
			cout << ans[i] << "\n";
	}
}
