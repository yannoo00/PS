#include <iostream>
#include <algorithm>

using namespace std;

int coin[10];

int main(void)
{
	int n,k;
	cin >> n >> k;
	
	for(int i=0; i<n; i++)
	{
		cin >> coin[i];
	}
	
	int remnant = k;
	int used = 0;
	
	for(int i=n-1; i>=0; i--)
	{
		if(remnant==0)
		{
			cout << used;
			return 0;
		}
		
		if(remnant < coin[i])
		{
			continue;
		}
		else
		{
			used += remnant/coin[i];
			remnant -= coin[i]*(remnant/coin[i]);
		}
	}
	
	cout <<used;
}
