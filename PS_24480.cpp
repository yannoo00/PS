#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n, m, r, from, to;
vector<int> edge[200001];
int sequence[200001];
bool visited[200001];
int cnt;

void DFS(int vertex)
{
	sequence[vertex] = ++cnt;	
	visited[vertex] = 1;
	
	for(int i=0; i<edge[vertex].size(); i++)
	{
		if(visited[edge[vertex][i]] == false)
		{
			DFS(edge[vertex][i]);
		}
	}
}

int main(void)
{	
	
	cin >> n >> m >> r;
	
	int from, to;
	
	for(int i=1; i<=m; i++)
	{
		cin >> from >> to;

		edge[from].push_back(to);
		edge[to].push_back(from);
	}
	for(int i=1; i<=m; i++)
	{
		sort(edge[i].begin(), edge[i].end(), greater<>());
	}
	
	DFS(r);

	for(int i=1; i<=n; i++)
	{
		cout << sequence[i] <<"\n";
	}
}
