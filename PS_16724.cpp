#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>
#include <string>

using namespace std;

typedef pair<int, int> pii;

int n, m;
string s;

//int arr[1001][1001];
pii parent[1001][1001];
bool isRoot[1001][1001];
vector<pair<pii, pii>> edge;

//int dir[4][2] = {{-1,0},{1,0},{0,-1},{0,1}}; // U D L R 

pii Find(int r, int c)
{
	 pii p = parent[r][c];

	 if(p.first==r && p.second == c) return {r,c};
	 else return parent[r][c] = Find(p.first, p.second);
}

int main()
{
	 cin >> n >> m;

	 for(int i=0; i<n; ++i)
	 {
	 cin >> s;
	 for(int j=0; j<m; ++j)
	 {
	 parent[i][j] = {i, j}; //초기화

	 if(s[j]=='U') edge.push_back({{i,j}, {i-1,j}});
	 else if(s[j]=='D') edge.push_back({{i,j}, {i+1,j}});
	 else if(s[j]=='L') edge.push_back({{i,j}, {i,j-1}});
	 else if(s[j]=='R') edge.push_back({{i,j}, {i,j+1}});
	 }
	 }
	 
	 for(int i=0; i<edge.size(); ++i)
	 {
	 pii v1 = {edge[i].first.first, edge[i].first.second};
	 pii v2 = {edge[i].second.first, edge[i].second.second};

	 pii p1 = Find(v1.first, v1.second);
	 pii p2 = Find(v2.first, v2.second);

	 if(p1.first == p2.first && p1.second == p2.second) continue;
	 
	 parent[p1.first][p1.second] = {parent[p2.first][p2.second].first, parent[p2.first][p2.second].second}; // Union
	 }
	 
	 int ans=0;

	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<m; j++)
	 {
	 if(parent[i][j].first == i && parent[i][j].second == j)
	 {
	 ans++;
	 }
	 }
	 }

	 cout << ans;
}
