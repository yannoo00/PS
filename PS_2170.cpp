#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

int n, from, to, ans;
int weight = 1000000000;
vector<pair<int, int>> line;
pair<int, int> curLine;

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		cin >> from >> to;
		line.push_back({from + weight, to + weight});
	}
	sort(line.begin(), line.end());
	
	from = line[0].first;
	to = line[0].second;
	curLine.first = from;
	curLine.second = to;

	if(n == 1)
	{
		ans += (to - from);
		cout << ans;
		return 0;
	}
	
	
	for(int i=1; i<n; i++)
	{
		from = line[i].first;
		to = line[i].second;
		
		if(from >= curLine.second)
		{
			ans += curLine.second - curLine.first;
			curLine.first = from;
			curLine.second = to;
			continue;
		}
		
		if(from < curLine.first)
			curLine.first = from;
		if(to > curLine.second)
			curLine.second = to;
	}
	ans += curLine.second - curLine.first;
	
	cout << ans;
}
