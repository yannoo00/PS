#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

int n, e, v1, v2, f, t, c;
int minimum[801];
vector<pair<int, int>> edge[801]; // <cost, vertex>

int LowCost(int start, int target)
{
	priority_queue< pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>> >pq;
	
	if(start == target)
		return 0;
	
	for(int i=1;i<801;i++) 
		minimum[i] = 987654321;
	minimum[start] = 0;
	
	for(int i=0; i<edge[start].size(); i++)
	{
		pq.push({edge[start][i].first, edge[start][i].second});
		minimum[edge[start][i].second] = edge[start][i].first;
	}
	int cost, vertex, nextC, nextV;
	while(!pq.empty())
	{
		cost = pq.top().first;
		vertex = pq.top().second;
		pq.pop();
		if(vertex == target)
			return cost;
		
		for(int i=0; i<edge[vertex].size(); i++)
		{
			nextV = edge[vertex][i].second;
			nextC = edge[vertex][i].first + cost;
			if(minimum[nextV] >= nextC)
			{
				minimum[nextV] = nextC;
				pq.push({nextC, nextV});
			}
		}
	}
	
	return 987654321;
}

int main(void)
{
	cin >> n >> e;
	if(!e)
	{
		cout << -1;
		return 0;
	}
	
	for(int i=0; i<e; i++)
	{
		cin >> f >> t >> c ;
		edge[f].push_back({c, t});
		edge[t].push_back({c, f});
	}
	cin >> v1 >> v2;
	
	if(edge[v1].size() == 0 || edge[v2].size() == 0)
	{
		cout << -1;
		return 0;
	}
	
	int a1, a2, a3, b1, b3, b2;
	a1 = LowCost(1, v1);
	a2 = LowCost(v1, v2);
	b3 = LowCost(v1, n);
	a3 = LowCost(v2, n);
	b1 = LowCost(1, v2);
	b2 = LowCost(v2, v1);
	
	int ans = min((a1+a2+a3), (b1+b2+b3));
	
	if(ans >= 987654321)
		cout<< -1;
	else
		cout << ans;
}
