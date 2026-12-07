#include <iostream>
#include <algorithm>
#include <queue>

using namespace std;

int arr[1001][1001];
int visited[1001];
int visited2[1001];
int n, m, v;
int cnt = 0;
int cnt2 = 1;

void DFS(int start)
{
	cnt++;
	if(cnt>n)
		return;
	
	cout << start<< " ";
	
	for(int i = 1; i<=n; i++)
	{
		if(arr[start][i]==1 && visited[i]==0)
		{
			visited[i] = 1;
			DFS(i);
			
		}
	}
}

void BFS(int start)
{	
	queue<int> q;
	q.push(start);
	visited2[start] = 1;
	
	while(!q.empty())
	{
		int target = q.front();
		q.pop();
		cout<<target<<" ";
		cnt2++;
		if(cnt2>n)
			break;
		
		for(int i= 1; i <= n; i++)
		{
			if(arr[target][i] == 1 && visited2[i] == 0)
			{
				q.push(i);
				visited2[i] = 1;
			}
		}
	}
}

int main(void)
{
	
	cin >> n >> m >> v;
	
	int v1, v2;
	for(int i= 0; i<m; i++)
	{
		cin >> v1 >> v2;
		arr[v1][v2]=1;
		arr[v2][v1]=1;
	}
	
	visited[v]=1;
	DFS(v);
	cout<<"\n";	
	BFS(v);
	
}
