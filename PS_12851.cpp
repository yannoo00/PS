#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>
#include <stack>
#include <iomanip>

using namespace std;

int n, k, ans; // <= 100,000
int MIN = 987654321;
int sec[100001];
int way[100001];

queue<pair<int, pair<int, int>>> q;

int main(void)
{   
	 cin >> n >> k;

	 for(int i=0; i<100001; i++)
	 {
	 sec[i] = 987654321;
	 }

	 q.push({n, {0, 1}});

	 while(!q.empty())
	 {
	 int cur_idx = q.front().first;
	 int cur_sec = q.front().second.first;
	 int cur_way = q.front().second.second;
	 q.pop();

	 //최솟값 갱신
	 if(sec[cur_idx] > cur_sec)
	 {
	 sec[cur_idx] = cur_sec;
	 way[cur_idx] = cur_way;

	 if(cur_idx+1 < 100001)
	 q.push({cur_idx+1, {cur_sec+1, cur_way}});
	 if(cur_idx-1 >= 0)
	 q.push({cur_idx-1, {cur_sec+1, cur_way}});
	 if(cur_idx*2 < 100001)
	 q.push({cur_idx*2, {cur_sec+1, cur_way}});
	 }
	 //이미 현재 최솟값인 경우, 새로운 방법을 찾은 것
	 else if(sec[cur_idx] == cur_sec)
	 {
	 way[cur_idx]++;

	 if(cur_idx+1 < 100001)
	 q.push({cur_idx+1, {cur_sec+1, cur_way}});
	 if(cur_idx-1 >= 0)
	 q.push({cur_idx-1, {cur_sec+1, cur_way}});
	 if(cur_idx*2 < 100001)
	 q.push({cur_idx*2, {cur_sec+1, cur_way}});
	 }
	 }

	 cout << sec[k] <<"\n"<< way[k];
}

/* input 1, 3일 때 
sec : 2 
way : 2 여야 하는데 2, 1 나옴

=> 동일한 최소 시간을 찾았을 때에도 큐에 push 해줘야함
*/
