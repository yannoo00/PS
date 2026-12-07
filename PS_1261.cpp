#include <iostream>
#include <string.h>
#include <algorithm>
#include <queue>
#include <vector>
#include <string>

using namespace std;

int n, m; //n = row, m = col
string s;
int arr[100][100];
priority_queue<pair<int, pair<int, int>>,
vector<pair<int, pair<int, int>>>, 
greater<pair<int, pair<int, int>>>> pq;
int dp[100][100];
int direction[4][2] = {{0,1},{0,-1},{-1,0},{1,0}};

int main()
{    
	 ios::sync_with_stdio(false);
	 cin.tie();

	 cin >> m >> n;
	 for(int i=0; i<100; i++)
	 {
	 for(int j=0; j<100; j++)
	 dp[i][j] = 987654321;
	 }

	 for(int i=0; i<n; i++)
	 {
	 cin >> s;
	 for(int j=0; j<m; j++)
	 {
	 arr[i][j] = s[j]-'0';
	 }
	 }
	 pq.push({0, {0, 0}});
	 dp[0][0] = 0;

	 while(!pq.empty())
	 {
	 int cost = pq.top().first;
	 int r = pq.top().second.first;
	 int c = pq.top().second.second;
	 pq.pop();
	 if(dp[r][c] < cost)
	 continue;

	 for(int i=0; i<4; i++)
	 {
	 int ncost;
	 int nr = r + direction[i][0];
	 int nc = c + direction[i][1];
	 if(nr>=n || nr<0 || nc>=m || nc<0)
	 continue;
	 
	 if(arr[nr][nc] == 1)
	 ncost = cost + 1;
	 else
	 ncost = cost;

	 if(dp[nr][nc] > ncost)
	 {
	 dp[nr][nc] = ncost;
	 pq.push({ncost, {nr, nc}});
	 }
	 }
	 }

	 cout << dp[n-1][m-1];
}
