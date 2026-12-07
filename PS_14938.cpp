#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;

int n, m, r, t, MAX, sum; //vertex, boundary, edge, item
int item[101];
int edge[101][101];
int dist[101];
bool visited[101];

queue<int> q;

int main()
{  
	 cin >> n >> m >> r;
	 for(int i=1; i<=n; i++)
	 {
	 cin >> t;
	 item[i] = t;
	 }

	 int v1, v2, l;
	 for(int i=0; i<r; i++)
	 {
	 cin >> v1 >> v2 >> l; // 1<=l<=15
	 edge[v1][v2] = l;
	 edge[v2][v1] = l;
	 }

	 for(int i=1; i<=n; i++)
	 {
	 for(int j=1; j<=n; j++) dist[j] = 987654321;
	 dist[i] = 0;
	 q.push(i);

	 while(!q.empty())
	 {
	 int cur = q.front();
	 q.pop();

	 for(int j=1; j<=n; j++)
	 {
	 int next_cost = edge[cur][j];
	 if(!next_cost) continue;
	 
	 next_cost += dist[cur];
	 if(next_cost < dist[j])
	 {
	 dist[j] = next_cost;
	 q.push(j);
	 }
	 }
	 }

	 sum = 0;
	 for(int j=1; j<=n; j++)
	 {
	 if(dist[j] <= m) sum += item[j];
	 }
	 if(sum > MAX) MAX = sum;
	 }
	 
	 cout << MAX;
}
