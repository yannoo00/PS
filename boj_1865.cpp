#include <iostream>
#include <string.h>
#include <algorithm>
#include <queue>
#include <vector>

using namespace std;

int T, n, m, w;
int INF = 987654321;
int cost[501];

int main()
{    
	 cin >> T;
	 for(int test =0; test<T; test++)
	 {
	 vector<pair<int, pair<int, int>>> edges;
	 for(int i=0; i<501; i++)
	 {
	 cost[i] = INF;
	 }
	 int s = 0;
	 int e = 0;
	 int t = 0;

	 cin >> n >> m >> w;
	 for(int i=0; i<m; i++)
	 {
	 cin >> s >> e >> t;
	 edges.push_back({t, {s, e}});
	 edges.push_back({t, {e, s}});
	 }
	 for(int i=0; i<w; i++)
	 {
	 cin >> s >> e >> t; //여기서 T는 줄어드는 시간
	 edges.push_back({-t, {s, e}});
	 }

	 // for(int i=1; i<=n; i++)
	 // {
	 //     edges.push_back({0, {n+1,i}});
	 // }
	 // n++;

	 bool cycle = false;
	 cost[1] = 0;

	 for(int i=1; i<=n; i++)
	 {
	 for(int j=0; j<edges.size(); j++)
	 {
	 int weight = edges[j].first;
	 int from = edges[j].second.first;
	 int to = edges[j].second.second;

	 // if(cost[from] == INF)
	 //     continue;

	 if(cost[from] + weight < cost[to])
	 {
	 cost[to] = weight + cost[from];
	 if(i == n)
	 cycle = true;
	 }
	 }

	 }
	 if(cycle)
	 cout << "YES\n";
	 else
	 cout << "NO\n";
	 }
}
