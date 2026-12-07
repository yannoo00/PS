#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
#include <cmath>

using namespace std;

int n, w, r, c;
vector<pair<int, int>> events;

int dp[1001][1001]; //dp[i][j] : i는 1번 차가 있는 사건 위치, j는 2번 차가 있는 사건 위치
int path[1001][1001];

int DFS(int car1, int car2)
{
	if(dp[car1][car2] != -1)
		return dp[car1][car2];
	
	int cur_event = max(car1, car2);
	int next_event = cur_event+1;
	
	if(next_event==w+1) // 현재 노드가 잎 노드면, 재귀호출을 할 필요 없이 0을 반환한다.
	{
		path[car1][car2] = -1;
		return 0;
	}
		
	
	int r1, r2, c1, c2;
	if(car1 == 0)
	{
		r1 = 1;
		c1 = 1;
	}
	else
	{
		r1 = events[car1].first;
		c1 = events[car1].second;
	}
	
	if(car2 == 0)
	{
		r2 = n;
		c2 = n;
	}
	else
	{
		r2 = events[car2].first;
		c2 = events[car2].second;
	}
	int car1_dist = abs(r1-events[next_event].first) + abs(c1-events[next_event].second);
	int car2_dist = abs(r2-events[next_event].first) + abs(c2-events[next_event].second);
	
	int case1 = DFS(next_event, car2)+car1_dist; // 1 move
	int case2 = DFS(car1, next_event)+car2_dist; // 2 move
	
	path[car1][car2] = 2; //path[car1][car2] = car1, car2에 위치한 상태에서 다음 사건으로 이동할 차의 번호
	if(case1 < case2)
		path[car1][car2] = 1;
	
	
	return dp[car1][car2] = min(case1, case2); 
}

int main(void)
{
	cin >> n >> w;
	
	events.push_back({0,0});
	for(int i=0; i<w; i++)
	{
		cin >> r >> c;
		events.push_back({r, c});
	}
	for(int i=0; i<=1000; i++)
		for(int j=0; j<=1000; j++)
			dp[i][j] = -1;

	cout << min(DFS(1,0)+abs(1-events[1].first)+abs(1-events[1].second),
				DFS(0,1)+abs(n-events[1].first)+abs(n-events[1].second)) <<endl;
	
	int cur = 2;
	int next;
	int car1 = 0;
	int car2 = 1;
	
	if(dp[1][0]+abs(1-events[1].first)+abs(1-events[1].second)
	   < dp[0][1]+abs(n-events[1].first)+abs(n-events[1].second))
	{
		car1 = 1;
		car2 = 0;
		cur = 1;
	}
	
	while(true)
	{
		cout << cur <<"\n";
		
		cur = path[car1][car2];	
		if(cur==1)
		{
			car1 = max(car1, car2)+1;
		}
		else if(cur==2)
		{
			car2 = max(car1, car2)+1;
		}
		else if(cur==-1)
		{
			break;
		}
	}
}
