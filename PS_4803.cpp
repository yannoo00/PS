#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <queue>
#include <string>
#include <stack>

using namespace std;

int n, m, v1, v2, ans;
int edge[501][501];
bool cycle[501];
int parent[501];

int Find(int v)
{
	if(parent[v] == v)
		return v;
	
	return parent[v] = Find(parent[v]);
}

int main(void)
{	
	int cnt = 0;
	while(true)
	{
		cnt ++;
		ans = 0;
		cin >> n >> m;
		
		if(n==0) return 0;
		
		for(int i=0; i<501; i++)
		{	
			parent[i] = i;
			cycle[i] = false;
			for(int j=0; j<501; j++)
				edge[i][j] = 0;
		}
		
		int p1, p2;
		
		for(int i=0; i<m; i++)
		{
			cin >> v1 >> v2;
			
			p1 = Find(v1);
			p2 = Find(v2);
			
			edge[v1][v2]++;
			edge[v2][v1]++;
			
			if(p1 == p2 || edge[v1][v2] > 1)
			{
				cycle[v1] = true;
				cycle[v2] = true;
			}
			
			parent[p2] = p1;
		}
		
		for(int i=1; i<=n; i++)
		{
			if(cycle[i])
				parent[Find(i)] = 0;
		}
		for(int i=1; i<=n; i++)
		{
			if(parent[i] == i)
				ans ++;
		}
		
		if(!ans)
			cout << "Case "<<cnt<<": No trees.\n";
		else if(ans==1)
			cout << "Case "<<cnt<<": There is one tree.\n";
		else
			cout << "Case "<<cnt<<": A forest of "<<ans<<" trees.\n";
	}
}
