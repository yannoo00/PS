//boj 11689
#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>
#include <map>

using namespace std;

long long n;
int prime[1000001];

int main()
{   
	 cin >> n;
	 long long ans = n;

	 bool nonPrime = false;
	 for(long long i=2; i*i <= n; i++)
	 {
	 if(n%i == 0)
	 {
	 ans = ans - ans/i;
	 while(n%i == 0)
	 {
	 n /= i;
	 }
	 }
	 }
	 if(n>1)
	 ans -= ans/n;

	 cout << ans;

}
