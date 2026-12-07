#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
#include <cmath>
#include <queue>

using namespace std;

int CCW(long long x, long long y, long long x2, long long y2, long long x3, long long y3)
{
	long long op = (x*y2 + x2*y3 + x3*y) - (x2*y + x3*y2 + x*y3);
	
	if(op>0) //반시계 방향
		return 1;
	if(op==0)
		return 0;
	else
		return -1;
}

int x, x2, x3, y, y2, y3, x4, y4, path1, path2, path3, path4;

int main(void)
{
	cin >> x >> y >> x2 >> y2 >> x3 >> y3 >> x4 >> y4;
	
	path1 = CCW(x, y, x2, y2, x3, y3);
	path2 = CCW(x, y, x2, y2, x4, y4);
	path3 = CCW(x3, y3, x4, y4, x, y);
	path4 = CCW(x3, y3, x4, y4, x2, y2);
	
	if(path1 * path2 <= 0 && path3 * path4 <= 0)
		cout << 1;
	else
		cout << 0;
}
