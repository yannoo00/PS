#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>

using namespace std;

stack<pair<int, int>> s;
int n, cur, front;
long long int ans;

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> n >> cur;
	s.push({cur,0});
	
	for(int i=1; i<n; i++)
	{
		int cnt = 0, same = 0;
		cin >> cur;
		
		while(!s.empty())
		{
			front = s.top().first;
			ans++;
			
			if(front <= cur)	
			{
				if(s.top().second > 0)
					ans += s.top().second;
				if(front == cur)
					same  = s.top().second+1;
				s.pop();	
			}
			else
				break;	
		}
		
		s.push({cur, same});
	}
	cout << ans;
}
