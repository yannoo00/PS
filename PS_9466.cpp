#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

int n, t, cnt, ans;
int g[100001];
int order[100001];
bool finished[100001];
int INF = 1e9;

void DFS(int node)
{
	 order[node] = cnt++;
	 int next = g[node];

	 if(order[next] <= order[node] && !finished[next]) //사이클 발견
	 {
	 ans -= (order[node] - order[next] +1);
	 }
	 else if(order[next]==INF)
	 {
	 DFS(next);
	 }

	 finished[node] = true;
}

int main(void)
{
	 cin.tie(NULL);
	 ios::sync_with_stdio(false);

	 cin >> t;

	 for(int test=0; test<t; test++)
	 {
	 cin >> n;   // <= 100,000

	 //초기화~
	 for(int i=0; i<=100000; i++)
	 {
	 order[i] = INF;
	 finished[i] = false;
	 }
	 cnt = 0;
	 ans = n;
	 //~초기화

	 for(int i=1; i<=n; i++)
	 {
	 cin >> g[i];
	 }

	 for(int i=1; i<=n; i++)
	 {
	 if(order[i] == INF)
	 {
	 DFS(i);
	 }
	 }

	 cout << ans <<"\n";
	 }
}
