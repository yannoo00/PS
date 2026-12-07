#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n;
int DP[31];

int Tile(int w)
{
	if(w%2 == 1)
		return 0;
	if(DP[w]!=0)
		return DP[w];
	
	for(int i=w; i>=4; i-=2)
	{
		DP[w] += Tile(w - i) * 2;
	}
	DP[w] += Tile(w - 2) * 3;
	
	return DP[w];
}

int main(void)
{
	cin >> n ;
	DP[0] = 1;
	DP[2] = 3;
	
	cout << Tile(n);
}
