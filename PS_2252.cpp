#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stack>
#include <vector>

using namespace std;

int n, m, v1, v2;
bool visited[32001];

vector<int> graph[32001];
vector<int> ans;

void DFS(int node)
{
	visited[node] = true;
	for(int i=0; i<graph[node].size(); i++)
	{
		int next = graph[node][i];
		if(visited[next])
			continue;
		
		DFS(next);
	}
	
	ans.push_back(node);
}

int main(void)
{
	cin >> n >> m;
	
	for(int i=0; i<m; i++)
	{
		cin >> v1 >> v2;
		graph[v1].push_back(v2);
	}
	
	for(int i=1; i<=n; i++)
	{
		if(!visited[i])
			DFS(i);
	}
	
	for(int i=ans.size()-1; i>=0; i--)
	{
		cout << ans[i] << " ";
	}
}
