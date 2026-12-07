#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <vector>
#include <queue>

using namespace std;

vector<int> tree[100001];
bool visited[100001];
int children[100001];
int n, r, q, v1, v2, u;

int DFS(int node)
{
	visited[node] = true;
	int next;
	int sum = 0;
	for(int i=0; i<tree[node].size(); i++)
	{
		next = tree[node][i];
		if(visited[next] == false)
		{
			sum += DFS(next);
		}
	}
	return children[node] = sum+1;
}

int main(void)
{
ios::sync_with_stdio(false); cin.tie(NULL);	
	
	cin >> n >> r >> q;
	for(int i=0; i<n-1; i++)
	{
		cin >> v1 >> v2;
		tree[v1].push_back(v2);
		tree[v2].push_back(v1);
	}
	
	DFS(r);
	
	for(int i=0; i<q; i++)
	{
		cin >> u;
		cout << children[u] << "\n";
	}
}
