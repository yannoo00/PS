#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int n, t,k ,s;
int dp[101][10001];
vector<pair<int, int>> things;

int main()
{
	cin >> n >> t; //개수 n, 무게 t

	for(int i=0; i<n; i++)
	{
		cin >> k >> s;
		things.push_back({k, s}); //공부시간, 배점
	}

	for(int i=1; i<=n; i++)
	{
		for(int j=1; j<=t; j++)
		{
			int cur_w = things[i-1].first; //공부 시간
			int cur_score = things[i-1].second; //배점

			if(cur_w > j) // 이 물건을 못담는 무게
				dp[i][j] = dp[i-1][j];
			else // 이 물건을 넣을 수 있는 경우 -> 안 넣기 vs 넣기 중에 더 가치 높은걸로 ㄱㄱ 
			{
				dp[i][j]= max(dp[i-1][j-cur_w] + cur_score, dp[i-1][j]);
			}
		}
	}
	cout << dp[n][t];

}
