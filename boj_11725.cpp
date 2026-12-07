#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

vector<vector<int>> vv;
vector<int> v;
int v1, v2;
int arr[100001];
int visited[100001];
int n;

void DFS(int parent, int me)
{
	arr[me] = parent;
	visited[me] = 1;
	
	for(int i=0; i < vv[me].size(); i++)
	{
		if(visited[vv[me][i]]==1)
			continue;
		
		DFS(me, vv[me][i]);
	}
}

int main(void)
{
	ios_base::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> n;
	
	
	for( int i =0; i <= n; i++)
	{
		vv.emplace_back(v);
	}
	
	for(int i = 1; i <= n-1; i++)
	{
		cin >> v1 >> v2;
		vv[v1].emplace_back(v2);
		vv[v2].emplace_back(v1);
	}
	
	
	DFS(0,1);
	
	for(int i=2;i<=n;i++)
		cout<< arr[i] <<"\n";
}
