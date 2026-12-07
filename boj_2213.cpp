#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>

using namespace std;

int weight[10001];
bool visited[10001];
vector<int> path[10001][2];
vector<int> edge[10001];
vector<int> independent;
int n, w, v1, v2;
int dp[10001][2];

void DFS(int node)
{
	visited[node] = true;
	
	dp[node][0] = 0;
	dp[node][1] = weight[node];
	
	vector<int> cand;
	
	for(int i=0; i<edge[node].size(); i++)
	{
		int next = edge[node][i];
		if(visited[next]) continue;
		
		DFS(next);
		
		dp[node][0] += max(dp[next][0], dp[next][1]);
		
		if(dp[next][0] > dp[next][1])
			path[node][0].push_back(next); 
		else
		{
			path[node][1].push_back(next);
			//cout << "Adding-"<<next<<"! ";
		}
			
		
		dp[node][1] += dp[next][0];
	}
}

void PathFinder(int node, bool state)
{
	visited[node] = true;
	int next;
	
	if(state)
	{
		independent.push_back(node);
		
		for(int i=0; i<edge[node].size(); i++)
		{
			next = edge[node][i];
			if(visited[next]) continue;	
			PathFinder(next, 0);
		}
	}
	else
	{
		for(int i=0; i<=1; i++)
		{
			for(int j=0; j<path[node][i].size(); j++)
			{
				next = path[node][i][j];
				if(visited[next]) continue;
				PathFinder(next, i);
			}
		}
	}
}

int main(void)
{
	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		cin >> w;
		weight[i+1] = w;
	}
	for(int i=0; i<n-1; i++)
	{
		cin >> v1 >> v2;
		edge[v1].push_back(v2);
		edge[v2].push_back(v1);
	}
	
	DFS(1);

	cout << max(dp[1][0], dp[1][1]) << endl;
	
	int key = 0;
	if(dp[1][1] > dp[1][0]) key = 1;
	
	for(int i=0; i<=n; i++) visited[i] = false;
	
	PathFinder(1,key);
	
	sort(independent.begin(), independent.end());
	for(int i=0; i<independent.size(); i++)
	{
		cout << independent[i] <<" ";
	}
}
