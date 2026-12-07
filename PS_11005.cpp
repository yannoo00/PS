#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>

using namespace std;

vector<char> v;

int main(void)
{
	int n, b;
	
	cin>> n >> b;
	
	long long int temp=1;
	 int x=0;
	
	for(int i=1; i<1000000000; i++)
	{
		temp = temp*b;
		
		if(temp>n)
		{
			x = i-1;
			break;
		}
	}
	
	
	 int t; //= n/pow(b,x);
	 int new_n=n; //= n-t;
	char num;
	
	while(true)
	{
		if(x<0)
		{
			
			break;
		}
		
		
		t = new_n/pow(b,x);
		new_n = new_n-(t * pow(b,x));
		x--;
		
		if(t>=10)
			v.push_back(t+55);
		else
			v.push_back(t+48);
	}
	
	for(int i=0;i<v.size();i++)
		cout<<v[i];
}
