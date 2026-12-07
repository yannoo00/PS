#include <iostream>
#include <algorithm>
#include <string>
#include <vector>

using namespace std;

int v, e, a, b;
bool visited[10001];
bool cut[10001];
int order[10001];
vector<int> g[10001];

bool isRoot;
int cnt;

int DFS(int node, bool isRoot)
{
	order[node] = cnt++; //DFS통한 방문순서 기록 -> 순수 dfs상 방문순서 확인용
	
	int ret = order[node];
	visited[node] = true;

	// if (isRoot) //루트인 경우 자식이 둘 이상이면 단절점
	// {
	// 	if (g[node].size() > 1) // 1->2, 2->1 같은 간선 있을 때 자식 둘로 간주
	// 	{
	// 		cut[node] = true;
	// 	}
	// }
	int child = 0;

	for (int i = 0; i < g[node].size(); i++)
	{
		int next = g[node][i]; //인접한 노드

		if (visited[next])   //이미 먼저 visited 했다는 것은 나를 부른 부모거나 나보다 깊은 곳에서 불렸을수도 있음
		{
			ret = min(ret, order[next]); //내가 연결되어있는 노드 중 dfs순서상 더 빨리 방문 가능한 노드
		}

		else //아직 방문한 적 없는 노드 
		{
			int next_order = DFS(next, false);
			child++;

			if (next_order >= order[node] && !isRoot) //내 자식 노드가 방문할 수 있는 노드가 나거나, 나보다 후순위인 경우, 나는 절단점
			{
				cut[node] = true;
			}

			ret = min(next_order, ret);
		}
	}
	if(isRoot)
	{
		if(child >1) cut[node] = true;
	}

	return ret;
}

int main()
{
	cin >> v >> e;

	//간선 입력받기 
	for (int i = 0; i < e; i++)
	{
		cin >> a >> b;
		
		if(a==b) continue;

		g[a].push_back(b);
		g[b].push_back(a);
	}
	/* 방문한적 없는 노드를 시작으로 DFS 돌리면서 중단점 찾기 
	*/
	for (int i = 1; i <= v; i++)
	{
		if (!visited[i])
		{
			isRoot = true;
			cnt = 0; 
			DFS(i, true); 
		}
	}
	
	int ans=0;
	vector<int> cand;
	for (int i = 1; i <= v; i++)
	{
		if (cut[i])
		{
			ans++;
			cand.push_back(i);
		}
	}

	cout << ans << endl;
	for (int i = 0; i < cand.size(); i++) cout << cand[i] << " ";
}
