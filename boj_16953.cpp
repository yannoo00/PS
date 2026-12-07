#include <iostream>

using namespace std;

int a, b;
int MIN = 1000000000;

void DFS(long long int n, int depth)
{
	if(n == b && depth<MIN)
	{
		MIN = depth;
		return;
	}
	
	if(n > b)
		return;
	
	DFS(n*2, depth+1);
	DFS(n*10+1, depth+1);
}

int main(void)
{
	cin >> a>> b;
	
	DFS(a,1);
	
	if(MIN == 1000000000)
		MIN = -1;
	cout<< MIN;
}
