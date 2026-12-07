#include <iostream>
#include <stack>

using namespace std;

stack <long long int> s;
long long int k;

int main(void)
{	
	int n;
	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		cin >> k;
		
		if(k==0)
			s.pop();
		else
			s.push(k);
	}
	
	long long int sum = 0;
	
	while(!s.empty())
	{
		sum += s.top();
		s.pop();
	}
	
	cout << sum;
}
