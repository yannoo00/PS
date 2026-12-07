#include <iostream>
#include <string>
#include <cmath>

using namespace std;

int main(void)
{
	int n;
	cin >> n;
	
	string s;
	cin >> s;
	
	unsigned long long arr[50] = {};
	unsigned long long sum=0;
	unsigned long long m = 1234567891;
	
	for(int i=0; i<n; i++)
	{
		arr[i] = s[i]-96;	
		int r = 1;
		
		for(int j=0; j<i; j++)
			r = (r%m * 31) % m;
		
		sum = (sum % m + ((arr[i] % m) * (r % m)) % m)%m;
	}	
	
	cout << sum;
}
