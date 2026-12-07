#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

int n, m, k;
int origin[2001][2001];
int white[2001][2001];
int black[2001][2001];

int blackDP[2001][2001];
int whiteDP[2001][2001];

string s;
string tmp;

int main(void)
{
	cin >> n >> m >> k;
	
	for(int i=1; i<=n; i++)
	{
		s = " ";
		cin >> tmp;
		s += tmp;
		
		for(int j=1; j<=m; j++)
		{
			if(s[j]=='W')
				origin[i][j] = 1;
		
			if((i%2==0 && j%2==0) || (i%2==1 && j%2==1)) //(검은색할거면 검은색 되야하고 하얀색 할거면 하얀색 되어야함)
			{
				if(origin[i][j] == 1) //하얀색이면 
					black[i][j] = 1; //검정으로 하려면 칠해야함
				else if(origin[i][j] == 0) // if black
					white[i][j] = 1; 
			}
			else if((i%2==1 && j%2==0) || (i%2==0 && j%2==1))
			{
				if(origin[i][j] == 1)
					white[i][j] = 1;
				else if(origin[i][j]==0)
					black[i][j] = 1;
			}
			
			blackDP[i][j] = blackDP[i][j-1]+blackDP[i-1][j]-blackDP[i-1][j-1] + black[i][j];
			whiteDP[i][j] = whiteDP[i][j-1]+whiteDP[i-1][j]-whiteDP[i-1][j-1] + white[i][j];			
		}
	}
	
	int sum = 9999999;
	
	for(int i=1; i+k-1<=n; i++)
	{
		for(int j=1; j+k-1<=m; j++)
		{
			sum = min
				( sum, min(blackDP[i+k-1][j+k-1]-blackDP[i+k-1][j-1]-blackDP[i-1][j+k-1]+blackDP[i-1][j-1],
						  whiteDP[i+k-1][j+k-1]-whiteDP[i+k-1][j-1]-whiteDP[i-1][j+k-1]+whiteDP[i-1][j-1]) );
		}
	}
	
	cout << sum;
}
