#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

long long int INF = 999999999999999999;
int n, m, f, t, c;
long long int mini[501];
vector<pair<pair<int, int>, long long int>> edge;

int main(void)
{
	cin >> n >> m;
	for(int i=0; i<501; i++)
		mini[i] = INF;
	
	for(int i=0; i<m; i++)
	{
		cin >> f >> t >> c ;
		edge.push_back({{f,t}, c});
	}
	mini[1] = 0;

	int from, to, cost;
		
	for(int i=1; i<=n-1; i++)
	{
			
		for(int j=0; j<edge.size(); j++)
		{
			from = edge[j].first.first;
			to = edge[j].first.second;
			cost = edge[j].second;
			
			if(mini[from] == INF) continue;
			if(mini[to] > cost + mini[from]) mini[to] = mini[from] + cost;
		}
	}
	
	for(int i=0; i<edge.size(); i++)
	{
		from = edge[i].first.first;
		to = edge[i].first.second;
		cost = edge[i].second;

		if(mini[from] == INF) continue;
		if(mini[to] > cost + mini[from]) 
		{
			cout << -1;
			return 0;
		}
	}
	
	for(int i=2; i<=n; i++)
	{
		if(mini[i]==INF)
			cout << -1 << "\n";
		else
			cout << mini[i] << "\n";
	}
}
