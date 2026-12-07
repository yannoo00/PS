#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

long long n;
int M = 1000000;
long long ans[2][2] = {1, 1, 1, 0};
long long temp[2][2];
long long origin[2][2] = {1, 1, 1, 0};

void Multiple(long long second[2][2])
{
	for(int i=0; i<2; i++)
	{
		for(int j=0; j<2; j++) temp[i][j] = 0;
	}
	
	for(int i=0; i<2; i++)
	{
		for(int j=0; j<2; j++)
		{
			for(int k=0; k<2; k++)
			{
				temp[i][k] += (ans[i][j]%M) * (second[j][k]%M);
				temp[i][k] %= M;
			}
		}
	}
	
	for(int i=0; i<2; i++)
	{
		for(int j=0; j<2; j++) ans[i][j] = temp[i][j]; //first를 갱신
	}
}

void Recursion(long long exponent)
{
	if(exponent == 2)
	{
		Multiple(origin);
		return;
	}
	
	if(exponent%2)
	{
		Recursion(exponent-1);
		Multiple(origin);
		return;
	}
	else
	{
		Recursion(exponent/2);	
		Multiple(ans);
	}
}

int main(void)
{
	cin >> n;
	
	if(n <= 1)
	{
		if(!n) cout << 0;
		else cout << 1;
		return 0;
	}
	
	Recursion(n);
	
	cout << ans[0][1];
}
