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

int n, temp, ans;
int arr[16][16];
//state 1 = 가로, 2 = 세로, 3 = 대각

void DFS(int r1, int c1, int r2, int c2, int state)
{
	 if(r2 == n-1 && c2 == n-1)
	 {
	 ans++;
	 return;
	 }

	 else if(state == 1)//가로
	 {
	 if(c2+1 < n && !arr[r2][c2+1]) //가로 이동
	 {
	 DFS(r2, c2, r2, c2+1, 1);
	 }
	 
	 if(c2+1 < n && r2+1 < n && !arr[r2+1][c2+1] && !arr[r2][c2+1] && !arr[r2+1][c2]) //대각 이동
	 {
	 DFS(r2, c2, r2+1, c2+1, 3);
	 }
	 }

	 else if(state == 2)//세로
	 {
	 if(r2+1 < n && !arr[r2+1][c2])
	 {
	 DFS(r2, c2, r2+1, c2, 2);
	 }

	 if(r2+1<n && c2+1 < n && !arr[r2][c2+1] && !arr[r2+1][c2] && !arr[r2+1][c2+1])
	 {
	 DFS(r2, c2, r2+1, c2+1, 3);
	 }
	 }

	 else if(state == 3)//대각
	 {
	 if(c2+1<n && !arr[r2][c2+1])
	 {
	 DFS(r2, c2, r2, c2+1, 1);
	 }
	 if(r2+1<n && !arr[r2+1][c2])
	 {
	 DFS(r2, c2, r2+1, c2, 2);
	 }
	 if(c2+1<n && r2+1<n && !arr[r2][c2+1] && !arr[r2+1][c2] && !arr[r2+1][c2+1])
	 {
	 DFS(r2, c2, r2+1, c2+1, 3);
	 }
	 }
}

int main(void)
{   
	 cin >> n;
	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<n; j++)
	 {
	 cin >> temp;
	 arr[i][j] = temp;
	 }
	 }

	 DFS(0,0,0,1,1);

	 cout << ans;
}
