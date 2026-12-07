#include <iostream>
#include <algorithm>

using namespace std;

int arr[50][50];
int m, n, k, t;
bool visited[50][50];

int needs;

void Recursion(int r, int c)
{	
	if(r-1>-1 && arr[r-1][c] && !visited[r-1][c])
	{
		visited[r-1][c] = 1;
		Recursion(r-1, c);
	}

	if(c-1>-1 && arr[r][c-1] && !visited[r][c-1])
	{
		visited[r][c-1] = 1;
		Recursion(r, c-1);
	}

	if(r+1<n && arr[r+1][c] && !visited[r+1][c])
	{
		visited[r+1][c] = 1;
		Recursion(r+1, c);
	}

	if(c+1<m && arr[r][c+1] && !visited[r][c+1])
	{
		visited[r][c+1] = 1;
		Recursion(r, c+1);
	}	
}

int main(void)
{
	int t;
	cin>>t;
	
	for(int i=0; i<t; i++)
	{
		needs = 0;
		
		for(int row=0; row<50; row++)
		{
			for(int col=0; col<50; col++)
			{
				arr[row][col]=0;
				visited[row][col]=0;
			}
		}
		
		cin >> m >> n >> k;
		
		int a, b;
		
		for(int j=0; j<k; j++)
		{
			cin >> a >> b;
			arr[b][a] = 1;
		}
		
		for(int row=0; row<n; row++)
		{
			for(int col=0; col<m; col++)
			{
				if(arr[row][col] && !visited[row][col])
				{
					needs++;
					visited[row][col]=1;
					Recursion(row,col);
				}
			}
		}
		
		cout << needs << "\n";
	}
	
}
