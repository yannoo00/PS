#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <stack>

using namespace std;

queue<int> q;
stack<int> STACK;
int n, k;
int parent[100001];
int cnt[100001];

int main(void)
{
	cin >> n >> k;
	
	for(int i=0; i<100001; i++)
	{
		cnt[i] = 987654321;
		parent[i] = i;
	}
		
	q.push(n);
	cnt[n] = 0;
	int cur;
	
	while(!q.empty())
	{
		cur = q.front();
		q.pop();
		
		if(cur == k)
		{
			cout << cnt[k] << endl;
			break;
		}
		int x = cur;
		
		if(x-1 >= 0 && cnt[cur]+1 < cnt[x-1])
		{
			q.push(x-1);
			parent[x-1] = cur;
			cnt[x-1] = cnt[cur]+1;
		}
		if(x+1 <= 100000 && cnt[cur]+1 < cnt[x+1])
		{
			q.push(x+1);
			parent[x+1] = cur;
			cnt[x+1] = cnt[cur]+1;
		}
		if(2*x <= 100000 && cnt[cur]+1 < cnt[x*2])
		{
			q.push(x*2);
			parent[x*2] = cur;
			cnt[x*2] = cnt[cur]+1;
		}
	}

	int prev = parent[k];
	
	STACK.push(k);
	while(prev != n)
	{
		STACK.push(prev);
		prev = parent[prev];
	}
	if(n!=k)
		STACK.push(n);
	
	while(!STACK.empty())
	{
		cout << STACK.top() << " ";
		STACK.pop();
	}
}
