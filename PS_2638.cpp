#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>
#include <stack>
#include <iomanip>

using namespace std;

int n, m, temp, cheese, timer;
int arr[100][100];
bool visited[100][100];
int dir[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};

void DFS(int r, int c)
{
	 visited[r][c] = true;

	 for(int i=0; i<4; i++)
	 {
	 int next_r = r + dir[i][0];
	 int next_c = c + dir[i][1];

	 if(next_r < 0 || next_r >= n || next_c < 0 || next_c >= m) continue;
	 if(visited[next_r][next_c]) continue;
	 if(arr[next_r][next_c] == 1) continue;

	 DFS(next_r, next_c);
	 }
}

int main(void)
{   
	 cin >> n >> m;

	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<m; j++)
	 {
	 cin >> temp;
	 arr[i][j] = temp;
	 if(temp) cheese++;
	 }
	 }

	 //모든 테두리에서 출발하는 DFS
	 for(int row = 0; row<n; row++)
	 {
	 if(!visited[row][0])
	 {
	 DFS(row, 0);
	 }

	 if(!visited[row][m-1])
	 {
	 DFS(row, m-1);
	 }
	 }

	 for(int col = 0; col < m; col++)
	 {
	 if(!visited[0][col])
	 {
	 DFS(0, col);
	 }

	 if(!visited[n-1][col])
	 {
	 DFS(n-1, col);
	 }
	 }
	 
// cout <<"\n";
// for(int i=0; i<n; i++)
// {
//     for(int j=0; j<m; j++)
//     {
//         cout << visited[i][j] << " ";
//     }
//     cout << "\n";
// }
	 

	 // 1로 표시된 구역 중 두 변 이상이 0인 경우 1시간 후 0으로 바꿈.

	 while(cheese > 0)
	 {
	 vector<pair<int, int>> melting_list;

	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<m; j++)
	 {
	 if(arr[i][j] == 1) //모든 치즈 구역에 대한 검사
	 {
	 int melt_side = 0;
	 
	 for(int k=0; k<4; k++) //{i, j} 기준 상하좌우 네 방향 검사
	 {
	 int next_r = i+dir[k][0];
	 int next_c = j+dir[k][1];

	 if(next_r < 0 || next_r >= n || next_c < 0 || next_c >= m) continue;
	 if(arr[next_r][next_c] == 0 && visited[next_r][next_c]) melt_side++;

	 if(melt_side >= 2)
	 {
	 //arr[i][j] = 0;
	 melting_list.push_back({i, j});
	 cheese--;
	 break;
	 }
	 }
	 }
	 }
	 }
	 

	 for(int i=0; i<melting_list.size(); i++)
	 {
	 arr[melting_list[i].first][melting_list[i].second] = 0;
	 visited[melting_list[i].first][melting_list[i].second] = true;
	 DFS(melting_list[i].first, melting_list[i].second);
	 }
	 timer ++;

//cout<<"\n";
// for(int i=0; i<n; i++)
// {
//     for(int j=0; j<m; j++)
//     {
//         cout << arr[i][j] <<" ";
//     }
//     cout<<endl;
// }      

//if(timer>50) break;
	 }

	 cout << timer;
}
