#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <queue>
#include <string>
#include <stack>

using namespace std;

int n, m, from, to, cost, departure, arrival;
int mini[1001];

vector<pair<int, int>> edge[1001];
priority_queue< pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>> > pq;

int main(void)
{
	cin >> n >> m;	
	
	for(int i=0; i<m; i++)
	{
		cin >> from >> to >> cost;
		edge[from].push_back({cost, to});
	}
	for(int i=0; i<=1000; i++)
	{
		mini[i] = 987654321;
	}
	
	cin >> departure >> arrival;
	
	mini[departure] = 0;
	pq.push({0, departure});
	
	int cur, cost, nextV, nextC;
	while(!pq.empty())
	{
		cur = pq.top().second;
		cost = pq.top().first;
		pq.pop();
		
		if(cur == arrival)
		{
			cout << mini[cur];
			return 0;
		}		
		
		if(cost > mini[cur])
			continue;
		
		for(int i=0; i<edge[cur].size(); i++)
		{
			nextV = edge[cur][i].second;
			nextC = edge[cur][i].first + cost;
			
			if(nextC < mini[nextV])
			{
				mini[nextV] = nextC;
				pq.push({nextC, nextV});
			}
		}
	}
}
