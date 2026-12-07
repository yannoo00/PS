#include <iostream>
#include <queue>
#include <string>

using namespace std;

queue<int> q;
string s;

int main(void)
{
	int n;
	cin>> n;
	string s;
	for(int i=0; i<n; i++)
	{
		cin >> s;
		if(s == "push")
		{
			int k;
			cin >> k;
			
			q.push(k);
		}
		else if(s == "pop")
		{
			if(q.empty()) cout <<-1<<"\n";
			
			else 
			{
				cout << q.front() <<"\n";
				q.pop();
			}
		}
		else if(s == "size")
		{
			cout << q.size()<<"\n";
		}
		else if(s == "empty")
		{
			cout<<(int)q.empty()<<"\n";
		}
		else if(s == "front")
		{
			if(q.empty()) cout <<-1<<"\n";
			else cout<<q.front()<<"\n";
		}		
		else if(s == "back")
		{
			if(q.empty()) cout <<-1<<"\n";
			else cout<<q.back()<<"\n";
		}	
	}
}
