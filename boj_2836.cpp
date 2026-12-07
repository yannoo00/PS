#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
#include <cmath>
#include <queue>

using namespace std;

long long int n, m, x1, x2, ans;
vector<pair<int, int>> reverses;

int main(void)
{
	cin >> n >> m;
	ans+=m;
	
	for(int i=0; i<n; i++)
	{
		cin >> x1 >> x2;
		if(x1 > x2)
			reverses.push_back({x2, x1}); //from x1 to x2
	}	
	sort(reverses.begin(), reverses.end());
	
	long long int maxi_departure=reverses[0].second;
	long long int mini_arrival=reverses[0].first;
	
	for(int i=1; i<reverses.size(); i++)
	{
		if(reverses[i].first > maxi_departure)
		{
			ans += (maxi_departure - mini_arrival)*2;
			maxi_departure = reverses[i].second;	
			mini_arrival = reverses[i].first;
		}
		else if(reverses[i].first < maxi_departure)
		{
			if(reverses[i].second > maxi_departure)
				maxi_departure = reverses[i].second;
		}
	}
	ans += (maxi_departure - mini_arrival)*2;
	
	cout << ans;
}
