#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n, m, r, cnt;
int sequence[100000];

vector<vector<int>> v(100000, vector<int>(0));

void DFS(int node)
{
	if(!sequence[node])
	{
		cnt++;
		sequence[node] = cnt;
	}
	else
		return;
	
	for(int i=0; i<v[node].size(); i++)
	{
		DFS(v[node][i]);
	}
}

int main(void)
{
	cin >> n >> m >> r;
	
	int from, to;
	for(int i=0; i<m; i++)
	{
		cin >> from >> to;
		v[from-1].push_back(to-1);
		v[to-1].push_back(from-1);
	}
	for(int i=0; i<n; i++)
	{
		sort(v[i].begin(),v[i].end());
	}
	
	DFS(r-1);
	
	for(int i=0; i<n; i++)
	{
		cout << sequence[i] << "\n";
	}
}
