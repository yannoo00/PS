#include <iostream>
#include <algorithm>
#include <cmath>

using namespace std;

int main(void)
{
	unsigned long long n;
	int t;
	cin >> t;
	
	for(int i=0; i<t; i++)
	{
		cin >> n;	
		
		unsigned long long j = n;
		bool check = true;
		
		if(n<=1)
		{
			cout << 2 <<"\n";
			continue;
		}
		
		while(true)
		{
			check = true;
			
			for(int k=2; k <= sqrt(j); k++)
			{
				if(j%k == 0)
				{
					check = false;
					break;
				}
			}
			
			if(check)
			{
				cout << j <<"\n";
				break;
			}
//cout<<"j++";
			j++;
		}
		
	}
	
	
}
