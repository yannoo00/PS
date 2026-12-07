#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
#include <cmath>
#include <queue>

using namespace std;

double status[8];
bool used[8];
int ans = 40320;
double x1, x2, x3, y_1, y2, y3;

int CCW(double x1, double y1, double x2, double y2, double x3, double y3)
{
	double value = (x1*y2 + x2*y3 + x3*y1) - (x2*y1 + x3*y2 + x1*y3);
	if(value<0) return -1;
	else return 1;
}

void Recursion(vector<double> v)
{
	for(int i=0; i<8; i++)
	{
		if(used[i] == true)
			continue;
		
		used[i] = true;
		v.push_back(status[i]);
		
		if(v.size()==8)
		{
			for(int i=0; i<8; i++)
			{
				int left, right;
				if(i == 0)
					left = 7;
				else
					left = i-1;
				if(i==7)
					right = 0;
				else
					right = i+1;
				
				x1 = 0, y_1 = v[left];
				x2 = v[i]/sqrt(2), y2 = x2;
				x3 = v[right], y3 = 0;
				int op = CCW(x1, y_1, x2, y2, x3, y3);
				
				if(op>0)
				{
					ans--;
					break;
				}
			}
		}
		else
			Recursion(v);
		
		v.pop_back();
		used[i] = false;
	}
}

int main(void)
{
	for(int i=0; i<8; i++)
		cin >> status[i];
	
	vector<double> vec;
	Recursion(vec);
	
	cout << ans;
}
