#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
#include <deque>

using namespace std;

int n, tmp;

int moving[1001];
int balloons[1001];

int main(void)
{
	cin >> n;
	
	for(int i=1; i<=n; i++)
	{
		cin >> moving[i];
		balloons[i] = 1; // 1 = alive, 0 = destroyed
	}
	
	int idx = 1;
	int last = moving[idx];
	
	cout << 1 <<" ";
	balloons[1] = 0;
	
	for(int cnt = 1; cnt <n; cnt++)
	{
		while(last!=0)
		{
			if(last<0)
			{
				if(idx==1)
					idx = n;
				else
					idx--;

				if(balloons[idx]==1)
				{
					last++;
				}
			}
			else if(last>0)
			{
				if(idx==n)
					idx = 1;
				else
					idx++;

				if(balloons[idx]==1)
				{
					last--;
				}
			}	
		}
		balloons[idx] = 0;
		last = moving[idx];		
		cout << idx <<" ";
	}
		
	
}
