#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

int n, m, f, t, c;
int mini[101][101];
vector<pair<int, int>> edge[101];

int main(void)
{
	cin >> n >> m;
	
	for(int i=0; i<m; i++)
	{
		 cin >> f >> t >> c;	
		edge[f].push_back({c, t});
	}
	
	int vertex, cost;
	for(int i=1; i<=n; i++) // n개의 정점에 대해 각각 다익스트라로 나머지 정점들까지의 최소를 구한다.
	{
		priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>> > pq;
		pq.push({0, i});
		
		while(!pq.empty())
		{
			cost = pq.top().first;
			vertex = pq.top().second;
			pq.pop();
			
			int nextV, nextC;
			for(int idx=0; idx<edge[vertex].size(); idx++)
			{
				nextV = edge[vertex][idx].second;
				nextC = edge[vertex][idx].first + cost;
				
				if(mini[i][nextV]==0 || mini[i][nextV] > nextC)
				{
					pq.push({nextC, nextV});	
					mini[i][nextV] = nextC;
				}
			}
		}
	}
	
	
	
	for(int i=1; i<=n; i++)
	{
		mini[i][i] = 0;
		for(int j=1; j<=n; j++)
		{
			cout << mini[i][j] << " ";
		}
		cout << "\n";
	}	
			
}
