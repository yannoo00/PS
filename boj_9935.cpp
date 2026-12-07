#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>
#include <string>

using namespace std;

string target;
string pattern;
stack<char> s;
int idx;
int cnt;
int arr[36];

int main(void)
{
	cin >> target;
	cin >> pattern;
	
	char last = pattern[pattern.size()-1];
	int size = pattern.size()-1;
	idx = size;
	char tmp;
	
	for(int i=0; i<target.length(); i++)
	{
		tmp = target[i];
		s.push(tmp);	
		idx = size;
		cnt = 0;
		
		if(tmp == last)
		{
			while(idx>=0)
			{
				if(!s.empty() && s.top() == pattern[idx])
				{
					arr[cnt] = s.top();

					s.pop();
					cnt++;
					
					if(idx == 0)
					{
						break;
					}
				}
				else
				{
					for(int i = cnt-1; i>=0; i--)
					{
						s.push(arr[i]);

					}
					break;
				}
				idx--;	
			}
		}
	}
	
	stack<char> ans;
	while(!s.empty())
	{
		ans.push(s.top());
		s.pop();
	}
	
	if(ans.empty())
		cout << "FRULA";
	else
	{
		while(!ans.empty())
		{
			cout << ans.top();
			ans.pop();
		}		
	}
	
}
