#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;

int n, m, k;

vector<pair<long long, int>> g[10001]; //cost, v2
long long dist[10001][21]; //0부터 20까지 포장 가능

priority_queue< pair<long long, pair<int, int>>, vector<pair<long long, pair<int, int>>>, greater<pair<long long, pair<int, int>>> > pq; // 비용, k 번호, 노드 번호

int main()
{  
	 cin.tie(NULL);
	 ios::sync_with_stdio(false);

	 cin >> n >> m >> k;

	 long long v1, v2, c;
	 for(int i=0; i<m; i++)
	 {
	 cin >> v1 >> v2 >> c;
	 g[v1].push_back({c, v2});
	 g[v2].push_back({c, v1}); //양방향 간선 추가
	 }
	 
	 
	 /* 도착지에서는 간선 푸쉬하지 않는다.
	 */
   for(int i=0; i<=n; i++)
   {
	 for(int j=0; j<=20; j++)
	 {
	 dist[i][j] = 9999999999999999;
	 }
   }

	 for(int i=0; i<=20; i++) //1번 노드는 포장을 몇 번 하던지 비용이 0이야.
	 dist[1][i] = 0;
	 pq.push({0, {0, 1}});   // 비용, 포장 횟수, 노드 번호
	 while(!pq.empty())
	 {
	 long long cost = pq.top().first;
	 int node = pq.top().second.second;
	 int wrapped = pq.top().second.first;
	 pq.pop();

	 if(node == n) continue;
	 if(dist[node][wrapped] < cost) continue;

	 int len = g[node].size();
	 for(int i=0; i<len; i++)
	 {
	 int next = g[node][i].second;
	 long long edgeCost = g[node][i].first;
	 if(next == node || next == 1) continue; //나 자신이나(이런 간선이 있나?) 1번으로는 돌아갈 필요 없다

	 //포장 안하고 push하는 경우
	 if(dist[next][wrapped] > cost + edgeCost)
	 {
	 dist[next][wrapped] = cost+edgeCost;
	 pq.push({dist[next][wrapped], {wrapped, next}});
	 }
	 //포장 해서 push하는 경우
	 if(dist[next][wrapped+1] > cost && wrapped+1 <= k)
	 {
	 dist[next][wrapped+1] = cost; //포장이니까 현재 노드까지 오는 비용만 가지고 다음 노드까지 갈 수 있다
	 pq.push({dist[next][wrapped+1], {wrapped+1, next}});
	 }
	 }
	 }
	 long long answer = 999999999999999;
	 for(int i=0; i<=k; i++)
	 {
	 answer = min(answer, dist[n][i]);
	 }
	 cout << answer;
}
