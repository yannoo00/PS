#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;

int n, k, a, b, c;

vector<pair<int, int>> g[100001]; // {cost, next}

int parent[18][100001];
int shortEdge[18][100001];
int longEdge[18][100001];
int depth[100001];

void DFS(int node, int p, int cost, int cnt)
{
	 depth[node] = cnt;
	 parent[0][node] = p;
	 shortEdge[0][node] = cost; //내 2^0번째 부모로 가는 간선 비용
	 longEdge[0][node] = cost;

	 for(int i=0; i<g[node].size(); i++)
	 {
	 int next = g[node][i].second;
	 if(next == p) continue;

	 DFS(next, node, g[node][i].first, cnt+1);
	 }
}

pair<int, int> getShortCost(int v1, int v2)
{
	 //LCA구하고 -> v1, v2에서 LCA까지 오는 과정에 있는 경로의 비용을 갱신한다.
	 //v1이 더 아래 level에 있다고 가정
	 //v1, v2가 같은 경우는 없다.
	 if(depth[v1] < depth[v2]) swap(v2, v1);
	 int shortCost = 1987654321;
	 int longCost = 0;
	 
	 for(int i=17; i>=0; i--)
	 {
	 if(depth[v1]-depth[v2] >= (1<<i)) //v1이 더 아래에 있는 노드
	 {
	 shortCost = min(shortCost, shortEdge[i][v1]);
	 longCost = max(longCost, longEdge[i][v1]);
	 v1 = parent[i][v1];
	 }
	 }
//cout<<"depth set: node v1=" <<v1 <<endl;
	 //깊이만 맞춰줬는데 같아질 수도 있다.
	 if(v1 == v2)
	 {
	 return {shortCost, longCost};
	 }

	 for(int i=17; i>=0; i--)
	 {
	 if(parent[i][v1] == parent[i][v2])
	 {
	 continue;
	 }
	 else //부모 다를 때에만 올려주면서 맞춰줌. -> 마지막엔 한 칸만 올라오면 부모가 같아진다(여기서 부모로 올려줘도 아직 같아진게 아님)
	 {
	 shortCost = min(shortCost, min(shortEdge[i][v1], shortEdge[i][v2]));
	 longCost = max(longCost, max(longEdge[i][v1], longEdge[i][v2]));
	 v1 = parent[i][v1];
	 v2 = parent[i][v2];
	 }
	 }
	 shortCost = min(shortCost, min(shortEdge[0][v1], shortEdge[0][v2]));
	 longCost = max(longCost, max(longEdge[0][v1], longEdge[0][v2]));

//cout << "v1:"<<v1 <<" v2:"<<v2 << " shortCost:"<<shortCost <<endl;    
	 v1 = parent[0][v1]; //이건 LCA 구하는 과정
	 v2 = parent[0][v2];

	 return {shortCost, longCost};
}

int main()
{  
	 cin.tie(NULL);
	 ios::sync_with_stdio(false);

	 /* 1번째 부모로 가는 간선 중 최소비용 = 나 to 1번째 부모 간선비용
	 2^1번째 부모로 가는 간선 중 최소비용 = min(2^0째 부모까지의 간선 중 최소비용, 2^0째 부모에서 2^0째 부모로 가는 간선 중 최소비용)
	 2^2번째 부모로 가는 간선 중 최소비용 = min(2^1째 부모까지의 간선 중 최소비용, 2^1째 부모에서 2^1째 부모로 가는 간선 중 최소비용)

	 shortEdge[i][j] = j번 노드에서 2^i번째 노드로 가는 간선 중 최소비용
	 shortEdge[i][j] = min(shortEdge[i-1][parent[i-1][j]], shortEdge[i-1][j])

	 shortEdge[0][j] = edge[j][i]
	 */

	 cin >> n;
	 for(int i=0; i<n-1; i++)
	 {
	 cin >> a >> b >> c;
	 g[a].push_back({c, b});
	 g[b].push_back({c, a});
	 }

	 for(int i=0; i<18; i++)
	 {
	 for(int j=0; j<100001; j++)
	 shortEdge[i][j] = 1987654321;
	 }

	 DFS(1, 0, 0, 0);
shortEdge[0][1] = 1987654321; //1번 노드에서 출발하니까 1번 노드의 부모는 필요 없다.

//cout <<"\n";
	 for(int i=1; i<=17; i++) //parent, shortEdge 채우기(2^0번째는 DFS로 채웠음)
	 {
	 for(int j=1; j<=n; j++) //node 번호
	 {
	 int prevParent = parent[i-1][j]; //j번 노드의 2^(i-1)번째 노드

	 parent[i][j] = parent[i-1][prevParent];
//cout<<parent[i][j]<<" ";            
	 if(parent[i][j] == 0) continue; // 범위 안의 노드가 아니면 경로의 최대/최소 간선을 갱신할 필요 없음

	 shortEdge[i][j] = min(shortEdge[i-1][prevParent], shortEdge[i-1][j]);
	 longEdge[i][j] = max(longEdge[i-1][prevParent], longEdge[i-1][j]);
	 }
//cout<<"\n";        
	 }

//cout << endl;
// for(int i=0; i<=17; i++)
// {
//     for(int j=1; j<=n; j++)
//     {
//         cout << parent[i][j] <<" ";
//     }
//     cout << endl;
// } 
// cout << "shortEdge"<<endl;
// for(int i=0; i<=17; i++)
// {
//     for(int j=1; j<=n; j++)
//     {
//         cout << shortEdge[i][j] <<" ";
//     }
//     cout << endl;
// } 

	 cin >> k;
	 int d, e;
	 for(int i=0; i<k; i++) //쿼리
	 {
	 cin >> d >> e;
	 
	 pair<int, int> answer = getShortCost(d, e);

	 cout << answer.first << " " << answer.second  <<"\n";
	 }

}
