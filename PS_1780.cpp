#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n; 
int arr[3000][3000];
int ans[3];

void Recursion(int r1, int r2, int c1, int c2, int seg)
{
	for(int i=r1; i<=r2; i++)
	{
		for(int j=c1; j<=c2; j++)
		{
			if(arr[i][j]!=arr[r1][c1])
			{
				
				for(int i=r1; i<=r2; i+=seg)
				{
					for(int j=c1; j<=c2; j+=seg)
					{
						Recursion(i, i+seg-1, j, j+seg-1, seg/3);
					}
				}
				
				return;
			}
		}
	}
	ans[arr[r1][c1]+1]++;
}

int main(void)
{
	cin >> n;
	
	for(int i=1; i<=n; i++)
	{
		for(int j=1; j<=n; j++)
		{
			cin >> arr[i][j];
		}
	}
	
	Recursion(1, n, 1, n, n/3);
	
	cout << ans[0] << "\n" << ans[1] << "\n" <<ans[2];
}
