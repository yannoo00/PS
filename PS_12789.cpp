#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>

using namespace std;

int n, tmp;
stack<int> line;

int main(void)
{
	cin >> n;
	int current = 1;
	
	for(int i=0; i<n; i++)
	{
		cin >> tmp;
		
		if(tmp==current)
		{
			current++;
		}
		else
		{
			while(!line.empty() && line.top()==current)
			{
				line.pop();
				current++;
			}
			if(tmp == current)
				current ++;
			else
				line.push(tmp);
		}
	}
	
	while(!line.empty())
	{
		if(current == line.top())
		{
			line.pop();
			current++;
		}
		else
			break;
	}
	
	
	if(current == n+1)
		cout << "Nice";
	else
		cout << "Sad";
	
}
