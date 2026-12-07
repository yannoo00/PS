#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
#include <deque>

using namespace std;

int n, m, tmp;

deque<int> D;
int state[100001];

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> n;	
	
	for(int i=0; i<n; i++)
	{
		cin >> tmp;
		state[i] = tmp;
	}
	
	for(int i=0; i<n; i++)
	{
		cin >> tmp;
		if(!state[i])
		{
			D.push_back(tmp);
		}
			
	}
	
	cin >> m;
	for(int i=0; i<m; i++)
	{
		cin >> tmp;
			
		D.push_front(tmp);
		cout << D.back() << " ";
		D.pop_back();
	}
}
