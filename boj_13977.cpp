#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>

using namespace std;

int n, m, k;
long long p = 1000000007;
long long facto[4000001];

long long my_pow(long long base)
{
	 long long result = 1;
	 long long exp = p-2;
	 
	 while(exp)
	 {
	 if(exp & 1)
	 result = result * base % p;
	 exp = exp>>1;
	 base = (base * base) % p;
	 }

	 return result;
}

int main()
{    
	 cin.tie(NULL);
	 ios::sync_with_stdio(false);

	 facto[0] = 1;
	 facto[1] = 1;
	 for(int i=2; i<=4000000; i++)
	 {
	 facto[i] = facto[i-1]*i%p;
	 }

	 cin >> m;
	 for(int i=0; i<m; i++)
	 {
	 cin >> n >> k;

	 cout << ( facto[n] * (my_pow((facto[n-k]*facto[k])%p)) %p ) %p <<"\n";
	 }
}
