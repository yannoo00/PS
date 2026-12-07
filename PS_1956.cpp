#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

int n, m, f, t, c;
int mini[401][401];
bool cycle[401][2];
vector<pair<int, int>> edge[401];

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> n >> m;
	
	for(int i=0; i<m; i++)
	{
		cin >> f >> t >> c;	
		edge[f].push_back({c, t});
		cycle[f][0] = true;
		cycle[t][1] = true;
	}
	for(int i=0; i<=n; i++)
		for(int j=0; j<=n; j++)
			mini[i][j] = 987654321;
	
	
	int vertex, cost;
	for(int i=1; i<=n; i++) // n개의 정점에 대해 각각 다익스트라로 나머지 정점들까지의 최소를 구한다.
	{
		if(!cycle[i][0] || !cycle[i][1])
			continue;
		
		priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>> > pq;
		pq.push({0, i});
		
		while(!pq.empty())
		{
			cost = pq.top().first;
			vertex = pq.top().second;
			pq.pop();
			
			if((vertex==i && cost!=0) || cost >= mini[i][i]) continue;
			
			int nextV, nextC;
			
			if(mini[i][vertex] >= cost)
			{
				if(cost!=0)
					mini[i][vertex] = cost;
			
				for(int idx=0; idx<edge[vertex].size(); idx++)
				{
					nextV = edge[vertex][idx].second;
					nextC = edge[vertex][idx].first + cost;

					if(mini[i][nextV] > nextC)
					{
						pq.push({nextC, nextV});	
						mini[i][nextV] = nextC;
					}
				}
			}
		}
	}
	
	int ans = 987654321;
	
	for(int i=1; i<=n; i++)
		ans = min(ans, mini[i][i]);
	if(ans >= 987654321)
		ans = -1;
	cout << ans;
}
