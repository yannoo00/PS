#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <vector>
#include <queue>

using namespace std;

vector<int> tree[10001];
int vertex[10001];
int dp[10001][2];
int n, v1, v2;

int DFS(int node, int state, int parent)
{
	if(dp[node][state]>-1)
		return dp[node][state];
	
	int sum = 0;
	int ans = 0;
	int next = 0;
	
	for(int i=0; i<tree[node].size(); i++)
	{	
		next = tree[node][i];
		if(next == parent) continue;
//cout<<"err?";
		
		if(state)
		{
			sum += DFS(next, 0, node);
		}
		else
		{
			sum += max(DFS(next, 1, node), DFS(next, 0, node));
		}
	}
	
	if(state == 1) ans += vertex[node];
	ans += sum;
	
	return dp[node][state] = ans;
}

int main(void)
{
	cin >> n;
	for(int i=1; i<=n; i++)
	{
		cin >> vertex[i];
	}
	for(int i=0; i<n-1; i++)
	{
		cin >> v1 >> v2;
		tree[v1].push_back(v2);
		tree[v2].push_back(v1);
	}
	for(int i=0; i<10001; i++)
	{
		for(int j=0; j<2; j++)
			dp[i][j] = -1;
	}
	
	cout << max(DFS(1,0,0), DFS(1,1,0));
}
