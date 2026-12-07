#include <iostream>
#include <string>
#include <stack>

using namespace std;

string bark;

int main(void)
{	
	int p1 = 0;
	int p2 = 0;
	char c1;
	char c2;
	
	while(true)
	{
		stack<char> q;
		
		getline(cin, bark);
		
		if(bark == ".")break;
		
		bool checker = true;
		
		for(int i=0;i<bark.length(); i++)
		{
			if(!checker)
				break;
			
			c1 = bark[i];
			
			if(c1=='(' || c1=='[')
			{
				q.push(c1);	
			}
			
			
			else if(c1 ==')')
			{
				if(q.empty())
				{
					checker = false;
//cout<< "this2 ";
					break;
				}
				
				
				c2 = q.top();

				if(c2=='[' )
				{
					checker = false;
//cout<< "this3 ";
					break;
				}

				else if(c2=='(')
				{
					q.pop();
//cout<< "ok1 ";				
				
				}
			}		
			
			else if(c1 ==']')
			{
				if(q.empty())
				{
					checker = false;
//cout<< "this4 ";
					break;
				}
					
				
				c2 = q.top();

				if(c2=='(')
				{
					checker = false;
//cout<< "this5 ";
					break;
				}

				else if(c2=='[')
				{
					q.pop();
//cout<< "ok2 ";
				
				}
			}	
		}
		
		
		if(!q.empty())
		{
			checker = false;
//cout<< "this6 ";
		}
			
		
		if(checker)
			cout<<"yes"<<"\n";
		else
			cout<<"no"<<"\n";
	}
}
