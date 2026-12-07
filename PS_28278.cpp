#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>

using namespace std;

int n, order, integer;
stack<int> STACK;

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		cin >> order;
		
		if(order==1)
		{
			cin >> integer;
			STACK.push(integer);
		}	
		else if(order == 2)
		{
			if(STACK.empty())
				cout << -1<<"\n";
			else
			{
				cout << STACK.top()<<"\n";
				STACK.pop();
			}
		}
		else if(order == 3)
		{
			cout<< STACK.size()<<"\n";
		}
		else if(order == 4)
		{
			cout << STACK.empty()<<"\n";
		}
		else if(order == 5)
		{
			if(STACK.empty())
				cout<<-1<<"\n";
			else
				cout<<STACK.top()<<"\n";
		}
	}
}
