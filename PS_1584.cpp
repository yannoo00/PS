#include <iostream>
#include <string.h>
#include <queue>

using namespace std;

int n, m;
int edge[501][501];
int mini[501][501];
int moving[4][2] = {{1,0},{-1,0},{0,-1},{0,1}}; //상하좌우
priority_queue < pair<int, pair<int, int>>>pq;

bool found= false;

int main()
{  
	 int x1, y1, x2, y2;
	 cin >> n;
	 for(int i=0; i<=500; i++)
	 {
	 for(int j=0; j<=500; j++)
	 {
	 mini[i][j] = 987654321;
	 }
	 }
	 edge[0][0] =  0;

	 for(int i=0; i<n; i++)
	 {
	 cin >> x1 >> y1 >> x2 >> y2;
	 if(x1>x2)
	 {
	 int tmp = x1;
	 x1 = x2;
	 x2 = tmp;
	 }
	 if(y1>y2)
	 {
	 int tmp = y1;
	 y1 = y2;
	 y2 = tmp;
	 }

	 for(int x = x1; x <= x2; x++)
	 {
	 for(int y = y1; y <= y2; y++)
	 {
	 edge[x][y] = 1;
	 }
	 }
	 }
	 cin >> m;
	 for(int i=0; i<m; i++)
	 {
	 cin >> x1 >> y1 >> x2 >> y2;
	 
	 if(x1>x2)
	 {
	 int tmp = x1;
	 x1 = x2;
	 x2 = tmp;
	 }
	 if(y1>y2)
	 {
	 int tmp = y1;
	 y1 = y2;
	 y2 = tmp;
	 }

	 for(int x = x1; x <= x2; x++)
	 {
	 for(int y = y1; y <= y2; y++)
	 {
	 edge[x][y] = 2;
	 }
	 }
	 }

	 pq.push( {0, {0,0}} );

	 while(!pq.empty())
	 {
	 int x = pq.top().second.first;
	 int y = pq.top().second.second;
	 int cost = -(pq.top().first);
	 pq.pop();

	 if(x == 500 && y == 500)
	 {
	 cout << mini[x][y];
	 found = true;
	 break;
	 }

	 for(int i=0; i<4; i++)
	 {
	 int next_x = x + moving[i][0];
	 int next_y = y + moving[i][1];
	 
	 if((next_x<=500 && next_x>=0) && (next_y<=500 && next_y >=0) && edge[next_x][next_y]<2)
	 {
	 if(mini[next_x][next_y] > cost + edge[next_x][next_y])
	 {
	 mini[next_x][next_y] = cost + edge[next_x][next_y];
	 pq.push( {-(mini[next_x][next_y]), {next_x, next_y} } );
	 }
	 }
	 }
	 }

	 if(!found)
	 cout << -1;
}
