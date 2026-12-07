#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <cmath>
#include <algorithm>
#include <string>

using namespace std;

typedef pair<int, int> pii;
int n, m, k, v, cnt;
int disposableOrder[1001];
int indegree[1001];
bool visit[1001];
vector<int> g[1001];
vector<int> answer;

void DFS2(int node)
{
	 visit[node] = true;

	 for(int i=0; i<g[node].size(); i++)
	 {
	 int next = g[node][i];
	 if(visit[next]) continue;

	 DFS2(next);
	 }

	 answer.push_back(node);
}

void FindCycle(int root, int node)
{
	 visit[node] = true;

	 for(int i=0; i<g[node].size(); i++)
	 {
	 int next = g[node][i];

	 if(next == root)
	 {
	 cout << 0;
	 exit(0);
	 }
	 if(visit[next]) continue;

	 FindCycle(root, next);
	 }
}

int main()
{
	 cin >> n >> m;

	 for(int i=0; i<m; i++)
	 {
	 cin >> k;
	 int prev = 0;
	 for(int j=0; j<k; j++)
	 {
	 cin >> v;
	 g[prev].push_back(v);
	 if(j!=0) indegree[v] += 1;
	 prev = v;
	 }
	 }

	 for(int i=1; i<=n; i++)
	 {
	 for(int j=1; j<=n; j++) visit[j] = false;
	 FindCycle(i, i);
	 }
	 
	 for(int i=1; i<=n; i++) visit[i] = false;
	 for(int i=1; i<=n; i++)
	 {
	 if(!visit[i])
	 {
	 DFS2(i);
	 }
	 }
	 for(int i=answer.size()-1; i>=0; i--)
	 {
	 cout << answer[i] <<"\n";
	 }
}
