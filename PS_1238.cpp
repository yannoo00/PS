#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>

using namespace std;

int n, m, x, v1, v2, t;
int MIN[1001];
int comeBack[1001];
int MAX = 0;

vector<pair<int, int>> edges[1001];
vector<int> ans;
int main()
{   
	 iostream::sync_with_stdio(false);
	 cin.tie(NULL);

	 cin >> n >> m >> x;

	 for(int i=0; i<m; i++)
	 {
	 cin >> v1 >> v2 >> t;
	 edges[v1].push_back({t, v2});
	 }

	 for(int starter = 1; starter<=n; starter++)
	 {
	 priority_queue< pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> pq;
	 //cost, v1, v2 순서. -> v2가 있는게 에러임.
	 int cur_cost, cur_v1, cur_v2 = 0;
	 for(int i=1; i<=n; i++)
	 MIN[i] = 987654321;

	 MIN[starter] = 0;

	 
	 pq.push({0, {starter, edges[starter][0].second}});
	 while(!pq.empty()) // pq = {cost, {v1, v2}}
	 {
	 cur_cost = pq.top().first;
	 cur_v1 = pq.top().second.first;
	 pq.pop();

	 if(cur_cost > MIN[cur_v1]) continue;

	 for(int i=0; i<edges[cur_v1].size(); i++)
	 {
	 int nxt_cost = cur_cost + edges[cur_v1][i].first;
	 int nxt_v = edges[cur_v1][i].second;

	 if(nxt_cost < MIN[nxt_v])
	 {
	 MIN[nxt_v] = nxt_cost;
	 pq.push({ nxt_cost, {nxt_v, edges[nxt_v][0].second}});
	 }
	 }
	 }

	 if(starter == x)
	 {
	 for(int i=1; i<=n; i++)
	 {
	 comeBack[i] = MIN[i];
	 }
	 }

	 ans.push_back(MIN[x]);
	 }

	 for(int i=1; i<=n; i++)
	 {
	 int cand = ans[i-1] + comeBack[i];
	 if(cand > MAX)
	 MAX = cand;
	 }
	 cout << MAX;
}
