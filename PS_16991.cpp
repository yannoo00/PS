#include <iostream>
#include <algorithm>
#include <cmath>

using namespace std;

int n;
double loca[16][2];
double w[16][16];
double MIN = 1999999999;
double dp[16][1<<16];

double Search(int here, int visited)
{
	if((1<<n)-1 == visited)
	{
		return dp[here][visited] = w[here][0];
	}
	
	if(dp[here][visited]>0)
	{
		return dp[here][visited];
	}
	
	dp[here][visited]= 1999999999;
	for(int next=0; next<n; next++)
	{
		if((visited & (1<<next)) || !w[here][next]) //이미 방문한 곳이거나 
			continue;
		
		dp[here][visited] = min(dp[here][visited], w[here][next] + Search(next, visited|(1<<next)) );
	}
	return dp[here][visited];
}

int main(void)
{
	cin >> n;
	for(int i=0; i<16; i++)
	{
		for(int j=0; j<(1<<16); j++)
			dp[i][j] = -1;
	}
	
	double x, y, dist;
	
	for(int i=0; i<n; i++)
	{
		cin >> x >> y;
		loca[i][0] = x;
		loca[i][1] = y;
	}
	
	double d = 2.0;
	for(int i=0; i<n; i++)
	{
		for(int j=0; j<n; j++) 
		{
			dist = sqrt(pow((loca[i][0]-loca[j][0]),d)+ pow((loca[i][1]-loca[j][1]),d));
			
			w[i][j] = dist;
		}
	}
		
	MIN = min(MIN, Search(0, 1<<0));	
	
	cout.precision(6);
	cout << std::fixed;
	cout << MIN;
}
