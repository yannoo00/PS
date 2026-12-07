#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <set>

using namespace std;

int v, e, k, f, t, c;
int minimum[200001];
vector<pair<int, int>> edge[200001];
priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> q;

int main(void)
{
  ios::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> v >> e >> k;
	
	for(int i=0; i<e; i++)
	{
		cin >> f >> t >> c;
		edge[f].push_back({t, c});
	}

	for(int i=0;i<=200000;i++) 
		minimum[i] = 987654321;
	minimum[k] = 0;
	
	for(int i=0; i<edge[k].size(); i++)
	{
		if(minimum[edge[k][i].first] > edge[k][i].second)
		{
			q.push({edge[k][i].second, edge[k][i].first}); //<비용, 번호> 형태로 push -> 제일 적은 비용이 front
			minimum[edge[k][i].first] = edge[k][i].second;			
		}
	}
	
	
	int cost, vertex, nextV, nextC;
	while(!q.empty())
	{
		cost = q.top().first;
		vertex = q.top().second;
		if(cost > minimum[vertex])
		{
			q.pop();
			continue;
		}
		
		for(int i=0; i<edge[vertex].size(); i++)
		{
			nextV = edge[vertex][i].first;
			nextC = edge[vertex][i].second + cost;
			
			if(minimum[nextV] > nextC)
			{
				minimum[nextV] = nextC;
				q.push({nextC, nextV});
			}
		}
		q.pop();
	}

	for(int i=1; i<=v; i++)
	{
		int ans= minimum[i];
		if(ans == 987654321)
			cout << "INF\n";
		else
			cout << ans << "\n";
	}
}
