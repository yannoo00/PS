#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
#include <cmath>

using namespace std;

vector<pair<int, int>> dots;
int x, y;

int CCW(int x1, int y1, int x2, int y2, int x3, int y3)
{
	return (x2 - x1) * (y3-y1) - (x3-x1)*(y2-y1);
}

int main(void)
{
	for(int i=0; i<3; i++)
	{
		cin >> x >> y;
		
		dots.push_back({x, y});
	}
	
	int ans = CCW( dots[0].first, dots[0].second, dots[1].first, dots[1].second, dots[2].first, dots[2].second );
	if(!ans)
		cout << 0;
	else if(ans >0)
	{
		cout << 1;
	}
	else if(ans <0)
	{
		cout << -1;
	}
}
