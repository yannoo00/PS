#include <iostream>
#include <algorithm>

using namespace std;

int bestValue[101][100001];
int value[101];
int weight[101];

int main(void)
{
	int n, k;
	cin >> n >> k;
	
	for(int i =1; i<=n; i++)
		cin >> weight[i] >> value[i];
		
	for(int i=1; i<=n; i++)
	{
		for(int j = 1; j<=k; j++)
		{			
			if(weight[i] > j)
				bestValue[i][j] = bestValue[i-1][j];
			else 
				bestValue[i][j] = max( bestValue[i-1][j], bestValue[i-1][j-weight[i]] + value[i] );
		}
	}

	cout << bestValue[n][k];
}
