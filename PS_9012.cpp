#include <iostream>
#include <string>

using namespace std;

string bark;

int main(void)
{	
	int n;
	cin>> n;
	
	for( int i=0; i<n; i++)
	{
		cin>>bark;
		
		int nine = 0;
		int zero = 0;
		
		int open = 0;
		
		for(int i=0;i<bark.length(); i++)
		{
			if(bark[i]=='(') open++;
			else if(bark[i]==')') open--;
			
			if(open < 0)
			{
				cout<<"NO"<<"\n";
				break;
			}
		}
		
		if(open > 0)
			cout<<"NO"<<"\n";
		else if(open == 0)
			cout<<"YES"<<"\n";
	}
}
