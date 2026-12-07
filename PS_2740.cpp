#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int matrix1[100][100];
int matrix2[100][100];

int main(void)
{
	int r1, c1, r2, c2;
	
	cin >> r1 >> c1;
	
	for(int i=0; i<r1; i++)
	{
		for(int j=0; j<c1; j++)
		{
			cin >> matrix1[i][j];
		}
	}
	
	cin >> r2 >> c2;
	
	for(int i=0; i<r2; i++)
	{
		for(int j=0; j<c2; j++)
		{
			cin >> matrix2[i][j];
		}
	}
	
	int ans[r1][c2];
	for(int i=0; i<r1; i++)
	{
		for(int j=0; j<c2; j++)
		{
			ans[i][j] = 0;
		}
	}
	
	
	// c1 == r2
	for(int i=0; i<r1; i++)
	{
		for(int j=0; j<c1; j++)
		{
			
			
			for(int k=0; k<c2; k++)
			{
				ans[i][k] += matrix1[i][j]*matrix2[j][k];
			}
		}	
	}
	
	for(int i=0; i<r1; i++)
	{
		for(int j=0; j<c2; j++)
		{
			cout << ans[i][j] << " ";
		}
		cout << "\n";
	}
}
