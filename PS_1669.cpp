#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

long long x, y, k;

int main(void)
{
	cin >> x >> y;
	if(x==y)
	{
		cout << 0 ;
		return 0;
	}

	k=1;
	long long diff = y-x;

	while(k*k <= diff)
	{
		k+=1;
	}
	if(k*k > diff)
		k--;

	long long target = diff-(k*k);
//cout<<diff<<" "<<lack<<" "<<k<<endl;
	long long origin = k+k-1;

	if(target > k)
		cout << origin+2;
	else if(target >= 1)
		cout << origin+1;
	else cout << origin;
}
