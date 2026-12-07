#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

int n, m, r;
int from, to;

vector<int> edge[200001];
int visited[100001];
queue<int> q;

int cnt;

void BFS(int r)
{
	visited[r] = ++cnt;
	
	q.push(r);
	
	int next;
	
	while(!q.empty())
	{
		for(int i=0; i<edge[q.front()].size(); i++)
		{
			next = edge[q.front()][i];
			if(visited[next]==0)
			{
				q.push(next);
				visited[next] = ++cnt;
			}
		}
		q.pop();
	}
}

int main(void)
{
	cin >> n >> m >> r;
	
	for(int i=1; i<=m; i++)
	{
		cin >> from >> to;
		edge[from].push_back(to);
		edge[to].push_back(from);
	}
	for(int i=1; i<=m; i++)
	{
		sort(edge[i].begin(), edge[i].end());
	}
	
	BFS(r);
	
	for(int i=1; i<=n; i++)
	{
		cout << visited[i] <<"\n";
	}
}
