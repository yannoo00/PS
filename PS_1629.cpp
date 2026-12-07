#include <iostream>
#include <cmath>

using namespace std;

long long int a, b, c;

long long int Recursion(int exponent)
{
	if(exponent == 2)
		return ((a%c)*(a%c))%c;
	else if(exponent == 1)
		return a % c;
	
	if(exponent%2 == 0)
	{
		long long int result = Recursion(exponent/2);
		return result * result % c;
	}
	else
	{
		long long int result = Recursion(exponent/2);
		return ((result * result) % c * (a % c) )% c;
	}
		
}

int main(void) 
{
	cin >> a >> b >> c;
	 
	cout << Recursion(b);
}
