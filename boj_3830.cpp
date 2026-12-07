#include <iostream>
#include <algorithm>
#include <vector>
#include <string>

using namespace std;

int n, m;
int parent[100001];
long long weight[100001];
bool visit[100001];
vector<pair<int,int>> order; //저장해두고 나중에 사용
vector<pair<long long, int>> graph[100001]; //무게 차이, 상대 노드

int getParent(int node)
{
	if ( node == parent[node] )
	{
		return node;
	}
	else
	{
		return parent[node] = getParent(parent[node]);
	}
}

/* 이미 완성된 그래프를 DFS로 탐색해서 점수 찾기
*/
void DFS(int node, long long value)
{
	weight[node] = value;

	for (int i = 0; i < graph[node].size(); i++)
	{
	 int next_node = graph[node][i].second;
	 long long next_weight = graph[node][i].first + value; //현재 나의 무게 + 간선 무게로 push
		
	 if(visit[next_node])
	 {
	 continue;
	 }

	 visit[next_node] = true;
	 DFS(next_node, next_weight);
	}
}

int main()
{
	 cin.tie(NULL);
	 ios::sync_with_stdio(false);

	while (true)//여러개의 테스트 케이스
	{
		cin >> n >> m;
		if (n == 0 && m == 0) break;

		//이전 케이스 초기화 ~~~

	 order.clear();
		for (int i = 0; i <= 100000; i++)
		{
	 graph[i].clear();
		}
		for (int i = 0; i <= n; i++)
		{
			parent[i] = i;
			weight[i] = 0;
	 visit[i] = false;
		}
		
		// ~~~ 초기화

		char type;
		long long a, b, w;

		for (int i = 0; i < m; i++) //하나의 테스트 케이스 - m개 쿼리
		{
			cin >> type;

			if (type == '!') //무게 비교
			{
				cin >> a >> b >> w; //b가 a보다 w만큼 무겁다.

				int aP = getParent(a); //최종 부모
				int bP = getParent(b);
				//부모 통일
				if(aP!=bP)
					parent[aP] = bP;
				
				//간선에 가중치 줘서 그래프 만들기
				graph[a].push_back({w, b}); // a에서 b로 가는데에는 w 의 가중치
	 graph[b].push_back({-w, a}); // b에서 a로 가는데는 -w
			}
			else if (type == '?') //무게 찾아내기
			{
				cin >> a >> b;
	 
	 int aP = getParent(a); //최종 부모
				int bP = getParent(b);

				if(aP!=bP) //지금까지의 정보만으로는 비교 불가능
				{
	 order.push_back({-1,-1}); //unknown을 지금 푸시해줘야함
	 }
	 else //부모가 같다 = 지금까지의 정보로도 대답 가능
	 {
	 order.push_back({a,b});
	 }
			}
		}

		for (int i = 1; i <= n; i++)
		{
	 //정점번호 1부터 방문하지 않은 곳 다 방문
	 if(!visit[i])
	 {
	 visit[i] = true;
	 DFS(i, 0);
	 }
		}//값 설정 끝남

		for (int i = 0; i < order.size(); i++) //order에 따른 출력 
		{
	 int a = order[i].first;
	 int b = order[i].second;

	 if (a==-1)
	 cout << "UNKNOWN\n";
	 else
	 cout << weight[b] - weight[a] << "\n";
	 
		}

	}//테스트 케이스 반복

}
