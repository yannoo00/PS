#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>
#include <stack>

using namespace std;

int n, m, v1, v2, c;
int parent[40001][20]; //넉넉하게 20
int dist[40001][20]; 
int depth[40001];
bool visited[40001];

vector<pair<int, int>> edges[40001];

void DFS(int vertex, int level)
{
	 visited[vertex] = true;
	 depth[vertex] = level;

	 for(int i=0; i<edges[vertex].size(); i++)
	 {
	 int nxt = edges[vertex][i].first;
	 int cost = edges[vertex][i].second;

	 if(visited[nxt]) continue;

	 parent[nxt][0] = vertex; //2^0(1)번째 부모 노드
	 dist[nxt][0] = cost; //2^0(1)번째 부모 노드까지의 거리

	 DFS(nxt, level+1);
	 }
}

int main()
{   
	 cin >> n;
	 for(int i=0; i<n-1; i++)
	 {
	 cin >> v1 >> v2 >> c;
	 edges[v1].push_back({v2, c});
	 edges[v2].push_back({v1, c});
	 }

	 DFS(1, 0); //루트는 뭐가 되든 상관이 없다.

	 for(int i=1; i<20; i++)
	 {
	 for(int j=1; j<=n; j++)
	 {
	 if(parent[j][i-1]==0 || dist[j][i-1]==0) continue;

	 parent[j][i] = parent[parent[j][i-1]][i-1];
	 dist[j][i] = dist[j][i-1] + dist[parent[j][i-1]][i-1];
	 }
	 }
	 //부모 노드와 거기까지의 거리를 logN에 찾을 수 있다.

	 cin >> m;
	 for(int test=0; test<m; test++)
	 {
	 cin >> v1 >> v2;

	 //1. 레벨 맞추기
	 //더 깊은 노드를 v1이라고 하자.
	 if(depth[v1] < depth[v2])
	 {
	 int tmp = v2;
	 v2 = v1;
	 v1 = tmp;
	 }

	 int v1_move=0;
	 int v2_move=0;

	 //깊은 노드 끌어올리기
	 int diff = depth[v1] - depth[v2];

	 for(int i=19; i>=0; i--)
	 {
	 if(diff >= 1<<i)
	 {
	 diff -= 1 << i;
	 v1_move += dist[v1][i];
	 v1 = parent[v1][i];
//cout<<"dist "<<v1 << " and "<< i << " " << dist[v1][i]<<endl;                
	 }
	 }
//cout<<depth[v1] << depth[v2] <<endl;
	 if( v1 == v2 )
	 {
	 cout << v1_move <<endl;
	 continue;
	 }
	 //2. 올라가면서 LCA 찾기.

// cout<<"v1: "<<v1<<endl;
// cout<<"v2: "<<v2<<endl;
// cout<<"v1 M: "<<v1_move<<endl;
// cout<<"v2 M: "<<v2_move<<endl;

	 for(int i=19; i>=0; i--)
	 {
	 if(parent[v1][i] != parent[v2][i])
	 {
//cout<<"get: "<<i<<endl;

	 v1_move += dist[v1][i];
	 v1 = parent[v1][i];

	 v2_move += dist[v2][i];
	 v2 = parent[v2][i];
	 }
	 }
	 //v1 = parent[v1][0];
	 
	 v1_move += dist[v1][0];
	 v2_move += dist[v2][0];

//cout << parent[v1][0]<<", ";
	 cout << v1_move + v2_move <<"\n";

//cout<<"v1 M: "<<v1_move<<endl;
//cout<<"v2 M: "<<v2_move<<endl;

	 }

// for(int i=0; i<20; i++)
// {
//     for(int j=1; j<=n; j++)
//     {
//         cout << dist[j][i]<<" ";
//     }
//     cout<<"\n";
// }

}
