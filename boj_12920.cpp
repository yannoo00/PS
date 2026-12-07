#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

int N, M;
vector<pair<int, int>> stuff;

int dp[10001];

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> N >> M;
	
	int v, c, k;
	int sum;
	
	for(int i=0; i<N; i++)
	{
		sum = 0;
		cin >> v >> c >> k;	
		if(k>=2)
		{
			int fi;
			int j=0;
			while(true)
			{
				if(sum + pow(2,j)>k)
				{
					fi = j-1;
					break;
				}
					
				sum += pow(2,j);
				stuff.push_back({v*pow(2,j), c*pow(2,j)});
				j++;
			}
			int last = k - sum;
			while(last!=0)
			{
				if(pow(2, fi) <= last)
				{
					last -= pow(2, fi);
					stuff.push_back({v*pow(2,fi), c*pow(2,fi)});
				}
				fi--;
			}
		}
		else
			stuff.push_back({v, c});
	}
	
	for(int i=0; i<stuff.size(); i++) 
	{
		for(int j=M; j>=1; j--) 
		{
			if(stuff[i].first <= j)
			{
				dp[j] = max(dp[j], dp[j-stuff[i].first]+stuff[i].second);
			}
			
		}
	}

	int ans =0;
	for(int i=0; i<=M; i++)
		if(dp[i]>ans) ans = dp[i];
	
	cout << ans;
}
