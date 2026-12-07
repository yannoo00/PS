#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
#include <cmath>
#include <queue>

using namespace std;

int n, begining, ending, dist, home, office, maxi, cnt, point, idx;

priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> outer;
priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> inner;
int path[2][100001];

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		cin >> home >> office;
		if(office < home)
		{
			int tmp = home;
			home = office;
			office = tmp;
		}
		
		outer.push({office, i}); //office
		path[0][i] = home;
		path[1][i] = office;
	}
	cin >> dist;
	
	while(!outer.empty())
	{
		ending = outer.top().first;
		idx = outer.top().second;
		begining = ending - dist;
		
		inner.push({path[0][idx], idx});
		outer.pop();

		while(!inner.empty()) //삭제 연산
		{
			point = inner.top().first;
			idx = inner.top().second;
			
			if(point < begining)
			{
				inner.pop();
			}
			else
				break;
		}
		
		if(inner.size() > maxi)
			maxi = inner.size();
	}
	
	cout << maxi;
}
