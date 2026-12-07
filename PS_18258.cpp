#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <string>

using namespace std;

queue<int> Q;

string s;
int k;

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	int n;
	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		cin >> s;
		
		if(s =="push")
		{
			cin >> k;
			Q.push(k);
		}
		else if(s == "pop")
		{
			if(Q.empty())
				cout<<-1<<"\n";
			else
			{
				cout<<Q.front()<<"\n";
				Q.pop();
			}
		}
		else if( s == "size")
		{
			cout<<Q.size()<<"\n";
		}
		else if( s== "empty")
		{
			cout << Q.empty()<<"\n";
		}
		else if(s == "front")
		{
			if(Q.empty())
				cout<<-1<<"\n";
			else
			{
				cout<<Q.front()<<"\n";
			}			
		}
		else if (s == "back")
		{
			if(Q.empty())
				cout<<-1<<"\n";
			else
			{
				cout<<Q.back()<<"\n";
			}			
		}
		
	}
}
