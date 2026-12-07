#include <iostream>
#include <stack>
#include <queue>
#include <string>

using namespace std;

stack<int> s;
queue<string> q;

int arr[100000];

int main(void)
{
	int n;
	cin >> n;
	
	int ascending = 1;
	
	for(int i=0; i<n; i++)
		cin >> arr[i];
		
	for(int i=1; i<=arr[0]; i++)
	{
		s.push(i); q.push("+");
		ascending = i+1;
	}
//cout<<"ok1\n";	
	s.pop(); q.push("-");
	
	bool p=true;
	
	for(int i=1; i<n; i++)
	{
		if(s.empty())
		{
			s.push(ascending); q.push("+");
			ascending++;
		}
		
		if(arr[i]<s.top())
		{
			p = false;
			break;
		}
	
		else if(arr[i]>=s.top())
		{
//cout<<"ok1.5\n";	
			while(s.top() < arr[i])
			{
				s.push(ascending); q.push("+");
				ascending++;
			}
			s.pop(); q.push("-");
		}
	}
//cout<<"ok2\n";	
	if(!p)
		cout<< "NO\n";
	else
	{
		while(!q.empty())
		{
			cout<<q.front()<<"\n";
			q.pop();
		}
	}
	
}
