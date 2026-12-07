#include <iostream>
#include <algorithm>
#include <cmath>

using namespace std;

int n;

int main(void)
{
	cin >> n;
	
	int k = 2;
	
	while(true)
	{
		if((k-1)*(k-1)<=n && k*k>n)
		{
			cout<<k-1;
			break;
		}
		k++;
	}
}
