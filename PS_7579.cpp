#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int N, M;
vector<pair<int, int>> app;

int dp[10001];

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> N >> M;
	
	int tmp;
	int sum=0;
	for(int i=0; i<N; i++) //m
	{
		cin >> tmp;
		app.emplace_back(make_pair(0, tmp));
	}
	for(int i=0; i<N; i++) //c
	{
		cin >> app[i].first;
		sum += app[i].first;
	}	
	

	for(int i=0; i<N; i++) //앱 첫번째 부터 N까지
	{
		for(int j=sum; j>=0; j--) //cost 최대인 경우부터 0인 경우까지
		{
			if(app[i].first <= j)
				dp[j] = max( dp[j-app[i].first] + app[i].second, dp[j] );
			else
				break;
		}
	}
	
	for(int i=0; i<=sum; i++)	
	{
		if(dp[i]>=M)
		{
			cout<<i;
			return 0;
		}
	}
}
