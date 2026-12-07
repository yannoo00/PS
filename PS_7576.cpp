#include <iostream>
#include <algorithm>
#include <queue>

using namespace std;

int arr[1000][1000];
bool visited[1000][1000];
int day=0;

queue<pair<int, int>> q;

int n, m;

int main(void)
{	
	cin >> m >> n;
	
	for(int i=0; i<n; i++)
	{
		for(int j=0; j<m; j++)
		{
			cin >> arr[i][j];
			if(arr[i][j]==1)
			{
				q.push(make_pair(i,j));
			}
		}
	}
	
	int r, c;
	bool progress=false;
	
	while(!q.empty())
	{
		int len = q.size();
		for(int i=0; i<len; i++)
		{	

			r = q.front().first;
			c = q.front().second;
			
			if((r-1>-1 && arr[r-1][c]==0) && !visited[r-1][c])
			{
				arr[r-1][c]=1;
				q.push(make_pair(r-1,c));
				visited[r-1][c] = 1;

			}
			if((c-1>-1 && arr[r][c-1]==0) && !visited[r][c-1])
			{
				arr[r][c-1]=1;
				q.push(make_pair(r,c-1));	
				visited[r][c-1] = 1;

			}
			if((c+1<m && arr[r][c+1]==0) && !visited[r][c+1])
			{
				arr[r][c+1]=1;
				q.push(make_pair(r,c+1));
				visited[r][c+1] = 1;

			}
			if((r+1<n && arr[r+1][c]==0) && !visited[r+1][c])
			{
				arr[r+1][c]=1;	
				q.push(make_pair(r+1,c));
				visited[r+1][c] = 1;		

			}
			q.pop();
			

		}

		day++;
	}
	
	bool check =true;
	
	for(int i=0; i<n; i++)
	{
		for(int j=0; j<m; j++)
		{
			if(arr[i][j]==0)
				check = false;
		}
	}
	
	if(check)
		cout<<day-1;
	else
		cout<<-1;
}
