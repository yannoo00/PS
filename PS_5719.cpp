#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>

using namespace std;

int n, m, s, d, u, v, p;

int INF = 987654321;

int parent[500];
int edges[500][500];
vector<int> uncles[500];
bool visited[500];

void Destroy(int vertex)
{
	 if(visited[vertex]) return;

	 visited[vertex] = true;
	 
	 //부모와 삼촌 경로를 타고 가면서 전부 제거하기.
	 int son = vertex;
	 int target = parent[vertex];

	 if(target == son) return;

	 edges[target][son] = INF;
//cout<<target<< " to " <<son <<" eliminated\n";

	 Destroy(target);

	 for(int i=0; i<uncles[vertex].size(); i++)
	 {
	 target = uncles[vertex][i];
	 edges[target][son] = INF;
//cout<<target<< " to " <<son <<" eliminated\n";

	 Destroy(target);
	 }
}

int main()
{    
	 while(true)
	 {
	 priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
	 int cost[500];

	 for(int i=0;i<500;i++)
	 {
	 cost[i] = INF;
	 parent[i] = i;
	 visited[i] = false;
	 for(int j=0;j<500;j++)
	 edges[i][j] = INF;
	 }

	 cin >> n >> m;
	 if(!n && !m)
	 break;
	 
	 cin >> s >> d;

	 for(int i=0; i<m; i++)
	 {
	 cin >> u >> v >> p;
	 edges[u][v] = p;
	 }
	 cost[s] = 0;
	 pq.push({0, s});

	 while(!pq.empty()) //최소비용, 최단경로 찾기
	 {
	 int cur_v = pq.top().second;
	 if(pq.top().first > cost[cur_v])
	 {
	 pq.pop();
	 continue;
	 }

	 pq.pop();

	 for(int i=0; i<n; i++)
	 {
	 if(edges[cur_v][i] == INF) continue;

	 int nxt_v = i;
	 int nxt_cost = edges[cur_v][i] + cost[cur_v];

	 if(nxt_cost < cost[nxt_v])
	 {
	 cost[nxt_v] = nxt_cost;
	 pq.push({nxt_cost, nxt_v});

	 //부모 갱신, 삼촌 초기화
	 parent[nxt_v] = cur_v;
	 uncles[nxt_v].clear();
	 }
	 else if(nxt_cost == cost[nxt_v])
	 {
	 //삼촌 추가
	 uncles[nxt_v].push_back(cur_v);
	 }
	 }
	 }

	 Destroy(d); //최소비용 간선 제거

	 pq = {};
	 pq.push({0, s});

	 for(int i=0; i<n; i++)
	 {
	 cost[i] = INF;
	 }
	 cost[s] = 0;

	 while(!pq.empty()) //거의 최소비용 찾기 (최소비용 경로가 사라진 상태에서 2트)
	 {
	 int cur_v = pq.top().second;
	 if(pq.top().first > cost[cur_v])
	 {
	 pq.pop();
	 continue;
	 }

	 pq.pop();

	 for(int i=0; i<n; i++)
	 {
	 if(edges[cur_v][i] == INF) continue;

	 int nxt_v = i;
	 int nxt_cost = edges[cur_v][i] + cost[cur_v];

	 if(nxt_cost < cost[nxt_v])
	 {
	 cost[nxt_v] = nxt_cost;
	 pq.push({nxt_cost, nxt_v});
	 }
	 }
	 }

	 if(cost[d]==INF)
	 cout<<-1<<endl;
	 else
	 cout<<cost[d]<<endl;
	 }

}
