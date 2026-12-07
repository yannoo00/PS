#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <queue>

using namespace std;

int ladder, snake, from, to;
int moving[101];
int dp[101];
int best = 987654321;

queue<int> q;

int main(void)
{
	cin >> ladder >> snake;
	
	for(int i=0; i<ladder; i++)
	{
		cin >> from >> to;
		moving[from] = to;
	}
	for(int i=0; i<snake; i++)
	{
		cin >> from >> to;
		moving[from] = to;
	}
	
	q.push(1);
	while(!q.empty())
	{	
		int cur = q.front();
		if(cur == 100)
			break;
			
		if(moving[cur]>0)
		{
			dp[moving[cur]] = dp[cur];
			cur = moving[cur];
		}
			
		
		for(int i=1; i<=6; i++)
		{
			if(cur+i<=100 && !dp[cur + i])
			{
				dp[cur + i] = dp[cur] + 1;
				q.push(cur+i);
			}
		}
		q.pop();
	}
	
	cout << dp[100];
}
