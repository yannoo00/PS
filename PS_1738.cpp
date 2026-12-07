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

int n, m, u, v, c;

vector<pair<int, int>> degree[101];
stack<int> ans;

int pre[101];
int MIN[101];

int main()
{   
	 cin >> n >> m;
	 for(int i=0; i<m; i++)
	 {
	 cin >> u >> v >> c;
	 degree[u].push_back({v, -c});
	 }

	 for(int i=0; i<=n; i++) MIN[i]=987654321;
	 MIN[1] = 0;

	 for(int bellmanFord=0; bellmanFord<n-1; bellmanFord++) // 정점 수-1 만큼 반복
	 {
	 for(int i=1; i<=n; i++) // 정점 수만큼 반복
	 {
//cout<<i<<": processing..."<<endl;            
	 for(int j=0; j<degree[i].size(); j++) // 최종적으로 (간선 수 * 정점 수)만큼 실행
	 {
	 int nxt = degree[i][j].first;
	 int cost = degree[i][j].second;

	 if(MIN[i] + cost < MIN[nxt])
	 {
	 MIN[nxt] = MIN[i]+cost;
	 pre[nxt] = i;
	 }
	 }
	 }
	 }

//cout<<"ok1";

///////////////////minus cycle///////////////////
	 for(int bellmanFord=0; bellmanFord<1000; bellmanFord++) //언젠가 갱신될 수 밖에 없도록 가중치 최댓값.
	 {
	 for(int i=1; i<=n; i++)
	 {
	 for(int j=0; j<degree[i].size(); j++)
	 {
	 int nxt = degree[i][j].first;
	 int cost = degree[i][j].second;

	 if(MIN[i] + cost < MIN[nxt])
	 {
	 MIN[nxt] = MIN[i]+cost;
// cout<<"cur:"<<i<<" to "<<"next:"<<nxt<<endl;
// 여기서 음수 사이클에서 n까지 갈 수 있는지를 판단해야 함. 
// 모든 간선 검사 1회로는 검출이 안될 수도 있어서 이 코드로는 검사가 안된다?
// 그럼 v-1번 모든 간선에 대해 시도한다면? -> 83퍼 아웃
//
	 if(nxt == n)
	 {
	 cout << -1;
	 return 0;
	 }
	 }
	 }
	 }
	 }

	 if(MIN[n] == 987654321)
	 {
	 cout << -1;
	 return 0;
	 }

//cout<<"ok2"<<endl;
//cout<<"haha";
////////////////////////

	 int idx = n;

	 while(idx!=1)
	 {
	 ans.push(idx);
	 idx = pre[idx];
	 }
	 cout << 1 << " ";
	 while(!ans.empty())
	 {
	 cout<<ans.top()<<" ";
	 ans.pop();
	 }
}
