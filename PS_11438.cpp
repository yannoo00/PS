#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>
#include <cstdio>

using namespace std;

vector<int> tree[100001];
int depth[100001];
int parent[100001][18];
int visited[100001];
int n, m, n1, n2;

void DFS(int node, int level)
{    
	 visited[node] = 1;
	 depth[node] = level;

	 for(int i=0; i<tree[node].size(); i++)
	 {
	 int nxt = tree[node][i];
	 if(visited[nxt]) continue;

	 parent[nxt][0] = node;
	 DFS(nxt, level+1);
	 }
}

int main()
{    
	 ios::sync_with_stdio(false);
	 cin.tie(NULL);

	 //cin >> n;
	 scanf("%d", &n);
	 for(int i=0; i<n-1; i++)
	 {
	 scanf("%d %d", &n1, &n2);
	 tree[n1].push_back(n2);
	 tree[n2].push_back(n1);
	 }

	 DFS(1, 0);

	 for(int i=1; i<18; i++) //어떤 노드가 가질 수 있는 최대 2^n부모까지.
	 {
	 for(int j=1; j<=n; j++)
	 {
	 if(parent[j][i-1]!=0)
	 parent[j][i] = parent[parent[j][i-1]][i-1];
	 }
	 }

	 scanf("%d", &m);
	 //cin >> m;
	 for(int i=0; i<m; i++) //m개의 쌍 입력
	 {
	 scanf("%d %d", &n1, &n2);
	 //cin >> n1 >> n2;

	 if(n1 == n2)
	 {
	 //cout<<n1<<endl;
	 printf("%d\n", n1);
	 continue;
	 }

	 if(depth[n1] < depth[n2])
	 {
	 int tmp = n2;
	 n2 =  n1;
	 n1 = tmp;
	 } //level : n1 > n2로 설정(n1이 더 깊이 있다)

	 int diff = depth[n1] - depth[n2]; //레벨 차이

	 for(int j=17; j>=0; j--)
	 {
	 if(diff >= 1 << j)
	 {
	 //num = j;
	 n1 = parent[n1][j];
	 diff -= 1 << j; //diff 를 깎아서 범위를 예리하게 함
	 }
	 } //레벨 맞추기

	 if(n1 == n2)
	 {
	 //cout << n1 << endl;
	 printf("%d\n", n1);
	 continue;
	 }

	 for(int j=17; j>=0; j--)
	 {
	 if(parent[n1][j] != parent[n2][j])
	 //같으면 거기까지 올라갈 필요 없음. -> 즉 같아질 수 없음.
	 //다르다면 크게 줄여도 됨.
	 //최종적으로 범위만큼 전부 올라가면 반드시 부모는 찾을 수 밖에 없음
	 {
	 n1 = parent[n1][j];
	 n2 = parent[n2][j];
	 }
	 }
	 //최종 결과는 다를 때이다?! -> 부모로 가서 맞춰주기
	 //cout << parent[n1][0] << endl;
	 printf("%d\n", parent[n1][0]);

	 }//m개의 쌍 for문
}
