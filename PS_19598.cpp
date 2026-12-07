#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
#include <cmath>

using namespace std;

int n, t1, t2;
vector<pair<int, int>> meeting;

int main(void)
{
ios::sync_with_stdio(false); cin.tie(NULL);	
	
	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		cin >> t1 >> t2;
		meeting.push_back({t1, 1});
		meeting.push_back({t2, -1});
	}
	
	sort(meeting.begin(), meeting.end());

	int maxi = 0;
	int cnt  = 0;
	for(int i=0; i<2*n; i++)
	{
		cnt += meeting[i].second;
		maxi = max(maxi, cnt);
	}
	cout << maxi;
}
