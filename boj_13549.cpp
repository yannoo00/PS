#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

queue<int> q;
int trial[100001];
bool visited[100001];
int n, x;

int main(void)
{
	cin >> n >> x;
	
	q.push(n);
	int cur, cost;
	
	while(!q.empty())	
	{
		cur = q.front();
		
		cost = trial[cur];
		q.pop();
		
		if(cur == x)
		{
			cout << cost;
			return 0;
		}
		
		if(cur*2<100001 && !visited[cur*2])
		{
			q.push(cur*2);
			trial[cur*2] = cost;
			visited[cur*2] = true;
		}		
		if(cur-1>=0 && !visited[cur-1])
		{
			q.push(cur-1);
			trial[cur-1] = cost +1; 
			visited[cur-1] = true;
		}
		if(cur+1<100001 && !visited[cur+1])
		{
			q.push(cur+1);
			trial[cur+1] = cost +1;
			visited[cur+1] = true;
		}
	}
}
