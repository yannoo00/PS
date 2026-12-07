#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <algorithm>
#include <cmath>

using namespace std;

int dp[100001][8];
const int INF = 1000000007;
vector<int> edges[8];

int main()
{  
	 ios::sync_with_stdio(false);
	 cin.tie(nullptr);

	 int n;

	 cin >> n;

	 //그래프 만들기
	 edges[0].push_back(1); edges[0].push_back(2);

	 edges[1].push_back(0); edges[1].push_back(2); edges[1].push_back(3);

	 edges[2].push_back(0); edges[2].push_back(1); edges[2].push_back(3); edges[2].push_back(4);

	 edges[3].push_back(1); edges[3].push_back(2); edges[3].push_back(4); edges[3].push_back(5);

	 edges[4].push_back(2); edges[4].push_back(3); edges[4].push_back(5); edges[4].push_back(6);

	 edges[5].push_back(3); edges[5].push_back(4); edges[5].push_back(7);

	 edges[6].push_back(4); edges[6].push_back(7);

	 edges[7].push_back(5); edges[7].push_back(6);

	 dp[0][0] = 1;
	 for(int d=1; d<=n; ++d)
	 {
	 for(int i=0; i<=7; ++i)
	 {
	 int len = edges[i].size();
	 for(int j=0; j<len; ++j)
	 {
	 int next = edges[i][j];
	 dp[d][i] = (dp[d][i] + dp[d-1][next])%INF;
	 }
	 }
	 }

	 cout << dp[n][0];

	 return 0;
}
