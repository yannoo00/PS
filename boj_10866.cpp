#include <iostream>
#include <deque>
#include <string>

using namespace std;

deque<int> q;
string s;

int main(void)
{
	int n;
	cin>> n;
	string s;
	for(int i=0; i<n; i++)
	{
		cin >> s;
		if(s == "push_front")
		{
			int k;
			cin >> k;
			
			q.push_front(k);
		}
		else if(s == "push_back")
		{
			int k;
			cin >> k;
			
			q.push_back(k);
		}		
		else if(s == "pop_front")
		{
			if(q.empty()) cout <<-1<<"\n";
			
			else 
			{
				cout << q.front() <<"\n";
				q.pop_front();
			}
		}
		else if(s == "pop_back")
		{
			if(q.empty()) cout <<-1<<"\n";
			
			else 
			{
				cout << q.back() <<"\n";
				q.pop_back();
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
