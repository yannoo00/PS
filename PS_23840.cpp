#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>
#include <stack>
#include <iomanip>

using namespace std;
typedef pair<long long, int> pli;
typedef pair<long long, pair<int, int>> plpii;

int n, m, p, x, z, y; // n=100,000 , m=300,000
int num_to_p[100001];
int stopby[21];

long long dist[100001];
long long MIN = 1e18;
long long dp[1<<21][21];
long long edgesP[22][22]; //0은 출발지, 21은 도착지

vector<pli> edges[100001]; // 전체 간선 <= 300,000
priority_queue<pli, vector<pli>, greater<pli>> pq;

/* x 에서 출발해서 모든 stopby를 거쳐 z로 가는 최단 경로 구하기.
DFS(state) = 방문 상태가 state이고 현 위치가 cur일 때, z로 가는 최소 비용 return 
DFS 돌 때 정점은 0(출발점) ~ 1~p(경유점) ~ p+1(도착점) 상태임.
*/
long long DFS(int state, int cur)
{
//cout << "cur: "<<cur << endl;
	 long long ret = 1e18;

	 if(state == ((1<<p)-1))
	 {
	 //모든 경유지를 방문했으면 현재 위치에서 z로 이동
	 long long cand = edgesP[cur][p+1];
//cout<<"cur,cand: "<< cur << ", " << cand <<endl;        
	 return dp[state][cur] = cand;
	 }

	 for(int i=1; i<=p; ++i) //모든 경유점 방문해보기
	 {
	 int next = i;
	 long long edge_cost = edgesP[cur][next];

	 if(!edge_cost) //연결된 간선이 없다
	 {
	 continue;
	 }
	 if(state & (1<<(next-1))) // 이미 방문한 정점
	 {
	 continue;
	 }

	 int next_state = state + (1<<(next-1));
	 if(dp[next_state][next]!=0)
	 {
	 ret= min(ret, edge_cost + dp[next_state][next]);
	 }
	 else
	 {
	 ret = min(ret, edge_cost + DFS(next_state, next));
	 }
	 }

//cout << ret << endl;
	 return dp[state][cur] = ret;
}

int main(void)
{   
	 ios::sync_with_stdio(false);
	 cin.tie(nullptr);

	 cin >> n >> m;
	 long long u, v, w;
	 for(int i=0; i<m; ++i)
	 {
	 cin >> u >> v >> w;
	 edges[u].push_back({w, v});
	 edges[v].push_back({w, u});
	 }

	 cin >> x >> z;

	 cin >> p; // <= 20개

	 stopby[0] = x;
	 for(int i=1; i<=p; ++i)
	 {
	 cin >> y;
	 num_to_p[y] = i;
	 stopby[i] = y;
	 }
	 stopby[p+1] = z;

	 long long ans {0};
	 bool isFind = false;

	 // 모든 P에 대해 다익스트라
	 // 모든 P to P 최단거리 구해서 간선으로 저장
	 // X to 모든 P에 대한 간선과 모든 P to Z에 대한 간선으로 완전 탐색
	 // 이 떄 모든 정점을 방문했어야지만 인정
	 
	 // p to p 구하기(시작, 종료 지점 포함)

	 for(int i=0; i<=p+1; ++i)
	 {
	 for(int j=0; j<=n; ++j)
	 {
	 dist[j] = 1e18;
	 }
	 //출발점(x), 경유점(y), 도착점(z) 모두 포함해서 쌍방 최단 경로 구하고 edgesP에 저장
	 dist[stopby[i]] = 0;
	 pq.push({0, stopby[i]});
	 while(!pq.empty())
	 {
	 long long cost = pq.top().first;
	 int cur = pq.top().second;
	 pq.pop();

	 if(dist[cur] < cost) continue;
//cout <<"cur: "<<cur << endl;

	 int len = edges[cur].size();
	 for(int j=0; j<len; ++j)
	 {
	 int next = edges[cur][j].second;
	 long long edge_cost = edges[cur][j].first;
	 long long next_cost = edge_cost + cost;

	 if(dist[next] > next_cost)
	 {
	 pq.push({next_cost, next});
	 dist[next] = next_cost;
	 }
	 }
	 }

	 for(int j=0; j<=p+1; ++j)
	 {
	 if(i==j) continue;

	 edgesP[i][j] = dist[stopby[j]];
	 }
	 }

// edgesP에 0번 출발점 부터 p개의 경유점과 p+1번째의 도착점에 대한 쌍방향 최단경로를 저장해둠
// 따라서 edgesP에 사용하는 idx는 0출발점 1~p경유점 p+1도착점 
// for(int i=0; i<=p+1; ++i)
// {
//     for(int j=0; j<=p+1; ++j)
//     {
//         cout << edgesP[i][j] << " ";
//         //cout << dp[i][j] << " ";
//     }
//     cout << endl;
// }

	 DFS(0, 0);
	 
	 if(dp[0][0] == 1e18)
	 cout << -1;
	 else
	 cout << dp[0][0];
	 return 0;
}
