#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <map>

using namespace std;

vector<pair<string, int>> v;
map<string, int> MAP;

bool compare(pair<string, int>p1, pair<string, int>p2)
{
	if(p1.second == p2.second)
	{
		if(p1.first.size() == p2.first.size())
		{
			return p1.first < p2.first;	
		}
		return p1.first.size() > p2.first.size();
	}
	return p1.second > p2.second;
}

int main(void)
{	
	int n, m;
	
	cin >> n >> m;
	
	string s;
	
	for(int i=0; i<n; i++)
	{
		cin >> s;
		if(s.size()<m)
			continue;
		
		if(MAP.find(s)==MAP.end())
		{
			MAP[s]=1;
		}
		else
		{
			MAP[s]+=1;
		}
	}
	
	for(auto i : MAP)
	{
		v.push_back({i.first, i.second});
	}
	sort(v.begin(), v.end(), compare);
	
	for(int i = 0; i<v.size(); i++)
		cout << v[i].first<<"\n";
}
