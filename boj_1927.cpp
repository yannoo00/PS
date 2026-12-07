#include <iostream>
#include <algorithm>
#include <queue>

using namespace std;

priority_queue<int> q;

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	int n;
	cin >> n;
	
	int k;
	
	for(int i=0; i<n; i++)
	{
		cin >> k;
		
		if(k==0)
		{
			if(q.empty())
				cout<<0<<"\n";
			else
			{
				cout << -q.top()<<"\n";
				q.pop();
			}
		}
		else
		{
			q.push(-k);
		}
	}
}
