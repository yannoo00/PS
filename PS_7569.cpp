#include <iostream>
#include <vector>
#include <cmath>
#include <queue>
#include <algorithm>

using namespace std;

int box[100][100][100];
queue<pair<pair<int, int>, int>> q;

int m, n, h;

int main(void)
{
	cin >> m >> n >> h;
	
	int tmp;
	for(int i=0; i<h; i++)
	{
		for(int j=0; j<n; j++)
		{
			for(int k=0; k<m; k++)
			{
				cin >> tmp;
				box[j][k][i] = tmp;
				if(tmp == 1)
					q.push({{j,k},i});
			}
		}
	}
	q.push({{100,100},100});
	
	//first.first -> row, first.second -> col, second -> height
	int col, row, high;
	int day = -1;
	
	while(!q.empty())	
	{
		row = q.front().first.first;
		col = q.front().first.second;
		high = q.front().second;
		
		if(row==100) 
		{
			day++;
			q.pop();
			if(!q.empty())
				q.push({{100,100},100});	
			continue;
		}
		
		if(row>0 && box[row-1][col][high]==0)
		{
//cout<<"r-1";			
			box[row-1][col][high] = 1;
			q.push({{row-1,col},high});
		}

		if(row+1<=n-1 && box[row+1][col][high]==0)
		{
//cout<<"r+1";			
			box[row+1][col][high] = 1;
			q.push({{row+1,col},high});
		}
		
		if(col>0 && box[row][col-1][high]==0)
		{
//cout<<"c-1";			
			box[row][col-1][high] = 1;
			q.push({{row,col-1},high});
		}
		
		if(col+1<=m-1 && box[row][col+1][high]==0)
		{
//cout<<"c+1";			
			box[row][col+1][high] = 1;
			q.push({{row,col+1},high});
		}
		
		if(high>0 && box[row][col][high-1]==0)
		{
//cout<<"h-1";			
			box[row][col][high-1] = 1;
			q.push({{row,col},high-1});	
		}
		
		if(high+1<=h-1 && box[row][col][high+1]==0)
		{
//cout<<"h+1";			
			box[row][col][high+1] = 1;
			q.push({{row,col},high+1});	
		}
		
		q.pop();
	}
	
	bool ripe = true;
	
	for(int i=0; i<h; i++)
	{
		for(int j=0; j<n; j++)
		{
			for(int k=0; k<m; k++)
			{
				if(box[j][k][i]==0)
				{
					ripe = false;
					break;
				}	
			}
		}
	}
	if(!ripe)
		cout << -1;
	else cout << day;	
}
