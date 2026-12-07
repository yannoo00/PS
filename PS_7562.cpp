#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <queue>

using namespace std;

int t, curRow, curCol, targetRow, targetCol, len;

int chess[300][300];
int r[8] = { -2,-2,-1,-1,+1,+1,+2,+2 };
int c[8] = { -1,+1,-2,+2,-2,+2,-1,+1 };

int main(void)
{
	cin >> t;
	for(int test = 0; test < t; test++)
	{
		for(int i=0; i<300; i++)
			for(int j=0; j<300; j++)
				chess[i][j] = 0;
		queue<pair<int, int>> q;
		
		cin >> len >> curRow >> curCol >> targetRow >> targetCol;

		q.push({curRow, curCol});

		int row, col;
		bool ans = false;

		while(!q.empty())
		{
			if(q.front().first == targetRow && q.front().second == targetCol)
			{
				cout << chess[targetRow][targetCol]<<"\n";
				break;
			}			
			
			for(int i=0; i<8; i++)
			{
				row = q.front().first+r[i];
				col = q.front().second+c[i];

				if( row<0 || col<0 || row>=len || col>=len )
					continue;
				if(chess[row][col]>0)
					continue;

				chess[row][col] = chess[q.front().first][q.front().second] + 1;
				q.push( {row, col} );
			}
			q.pop();
		}
	}
}
