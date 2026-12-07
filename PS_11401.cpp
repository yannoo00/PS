#include <iostream>
#include <algorithm>
#include <cmath>

using namespace std;

long long int M = 1000000007;
long long int n, k;

long long int FactoMod(int t)
{
	long long int result = 1;
	for(int i=1; i<=t; i++)
	{
		result = result * i % M;
	}
	return result % M;
}

long long int MultiFacto(long long int e)
{
	if(e == 1)
	{
		return (FactoMod(n-k) * FactoMod(k)) % M;
	}
	else if(e%2 == 0)
	{
		long long int result = MultiFacto(e/2);
		return result * result % M;
	}
	else
	{
		long long int result = MultiFacto(e/2);
		return ((result * result) % M * (MultiFacto(1) % M)) %M;	
	}
}

int main(void)
{	
	cin >> n >> k;
	
	cout << (FactoMod(n) * MultiFacto(M-2)) % M;
}
