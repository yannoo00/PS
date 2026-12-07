#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

int T, n, m, t, s, g, h, a, b, d, x, gh;
int mini[2001][2001];

priority_queue< pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>> > pq;
vector<pair<int, int>> edge[2001];

int Dijkstra(int start, int target)
{
	mini[start][start] = 0;
	pq.push({0, start});

	int cost, vertex, nextC, nextV;
	while(!pq.empty())
	{
		cost = pq.top().first;
		vertex= pq.top().second;
		pq.pop();

		if(cost >= mini[start][vertex])
		{
			for(int i=0; i<edge[vertex].size(); i++)
			{
				nextC = edge[vertex][i].first + cost;
				nextV = edge[vertex][i].second;

				if(nextC < mini[start][nextV])
				{
					pq.push({nextC, nextV});
					mini[start][nextV] = nextC;
				}
			}
		}
	}
	
	return mini[start][target];
}

int main(void)
{
	cin >> T;
	for(int times = 0; times<T; times++)
	{
		pq = priority_queue< pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>> >();
		for(int i=0; i<2001; i++) edge[i].clear();
		vector<int> cand;
		
		cin >> n >> m >> t;
		cin >> s >> g >> h;
		
		for(int i=0; i<2001; i++)
			for(int j=0; j<2001; j++)
				mini[i][j] = 987654321;
		for(int i=0; i<m; i++)
		{
			cin >> a >> b >> d;
			
			edge[a].push_back({d, b});
			edge[b].push_back({d, a});
			if((a==g && b==h) || (a==h && b==g))
				gh = d;
		}
		for(int i=0; i<t; i++)
		{
			cin >> x;
			cand.push_back(x);
		}
		
		Dijkstra(s, g);
		int cost;
		sort(cand.begin(), cand.end());
		for(int i=0; i<cand.size(); i++)
		{
			Dijkstra(cand[i], g);
			cost = min(mini[cand[i]][g]+gh+mini[s][h], mini[cand[i]][h]+gh+mini[s][g]);
			if(cost == mini[s][cand[i]])
				cout << cand[i] <<" ";
		}
		cout << "\n";
	}
}
