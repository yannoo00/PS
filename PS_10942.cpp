#include <iostream>
#include <algorithm>
#include <vector>
#include <string>

using namespace std;

int arr[2000];
int reverse_arr[2000];
int p[2000][2000];
int check[2001][2001];

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	int n, m; 
	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		cin >> arr[i];
	}
	for(int i=0; i<n; i++)
	{
		for(int j=0; j<n; j++)
		{
			if(arr[i]==arr[j])
				p[i][j] = 1;
		}
	}
	
	
////////////////////////////////////////////////////////////
	bool palindrome = true;
	
	for(int i=0; i<n; i++)
	{
		for(int j=i; j<n; j++) 
		{
			if(check[i+1][j+1])
				continue;
			
			palindrome = true;
			for(int k=0; k<=(j-i)/2; k++)
			{
				if(!p[i+k][j-k])
				{
					palindrome = false;
					break;
				}
			}
			if(palindrome)
			{
				check[i+1][j+1] = 1;
				
				int r = i+2; 
				int c = j;
				while(r<=c)
				{
					check[r][c] = 1;	
					r += 1;
					c -= 1;
				}
			}
				
		}
	}
///////////////////////////////////////////////////////////
	cin >> m;
	int from, to;

	for(int i=0; i<m; i++)
	{
		cin >> from >> to;
		cout << check[from][to]<<"\n";
	}
}
