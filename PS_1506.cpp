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

int n;
int cost[100];
int SCC[100];
int MIN[100];
int edge[100][100];
int edge_reverse[100][100];
int visited[100];
int visited_reverse[100];

stack<int> sequence;

void DFS(int v)
{
	 for(int i=0; i<n; i++)
	 {
	 if(!edge[v][i] || visited[i]) continue;

	 visited[i] = 1;
	 DFS(i);
	 }

	 sequence.push(v);
}

void DFS_reverse(int v)
{
	 for(int i=0; i<n; i++)
	 {
	 if(!edge_reverse[v][i] || visited_reverse[i]) continue;

	 visited_reverse[i] = 1;
	 SCC[i] = SCC[v];
	 DFS_reverse(i);
	 }
}

int main()
{   
	 for(int i=0; i<100; i++) MIN[i] = 2100000000;

	 cin >> n;
	 for(int i=0; i<n; i++)
	 {
	 int tmp;
	 cin >> tmp;
	 cost[i] = tmp;
	 }

	 for(int i=0; i<n; i++)
	 {
	 string s;
	 cin >> s;
	 for(int j=0; j<s.length(); j++)
	 {
	 int tmp = s[j]-'0';
	 edge[i][j] = tmp;
	 edge_reverse[j][i] = tmp;
	 }
	 }
	 //dfs
	 for(int i=0; i<n; i++)
	 {
	 if(!visited[i])
	 {
	 visited[i] = 1;
	 DFS(i);
	 }
	 }
	 //Reverse dfs
	 int SCC_num = 1;
	 while(!sequence.empty())
	 {
	 int vtx = sequence.top();
	 sequence.pop();
	 if(!visited_reverse[vtx])
	 {
	 visited_reverse[vtx] = 1;
	 SCC[vtx] = SCC_num;
	 DFS_reverse(vtx);
	 SCC_num++;
	 }
	 }

	 for(int i=0; i<n; i++)
	 {
	 if(MIN[SCC[i]] > cost[i])
	 MIN[SCC[i]] = cost[i];
	 }

	 int sum=0;
	 for(int i=0; i<n; i++)
	 {
	 if(MIN[i+1]==2100000000) continue;
	 sum += MIN[i+1];
	 }
	 cout << sum;
}
