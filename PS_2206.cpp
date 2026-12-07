#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <queue>

using namespace std;

int n, m;
int arr[1000][1000];
int cnt[1000][1000][2];
int dr[4] = { -1, +1, 0, 0};
int dc[4] = { 0, 0, -1, +1};

string s;
queue<pair<pair<int, int>, int>> q;

int main(void)
{
	cin >> n >> m ;
	for(int i=0; i<n; i++)
	{
		cin >> s;
		for(int j=0; j<m; j++)
		{
			arr[i][j] = s[j]-'0';
		}
	}
	
	cnt[0][0][0] = 1;
	q.push({{0,0},0});
	int row, col, broken, nextR, nextC, nextB ;
	while(!q.empty())
	{
		row = q.front().first.first;
		col = q.front().first.second;
		broken = q.front().second;
		q.pop();
		
		if(row == n-1 && col == m-1)
		{
			break;
		}
		
		for(int i=0; i<4; i++)
		{
			nextR = row + dr[i];
			nextC = col + dc[i];
			nextB = broken;
			
			if(nextR<0 || nextC<0 || nextR>n-1 || nextC>m-1)
				continue;
			if(arr[nextR][nextC] == 1 && nextB == 1)
				continue;

			if(arr[nextR][nextC] == 1)
				nextB = 1;
			if(cnt[nextR][nextC][nextB]>0)
				continue;

			cnt[nextR][nextC][nextB] = cnt[row][col][broken]+1;
			q.push({{nextR, nextC}, nextB});
		}
	}
	
	int ans = max(cnt[n-1][m-1][0], cnt[n-1][m-1][1]); 
	if(ans == 0)
		cout << -1;
	else
		cout << ans;
}
