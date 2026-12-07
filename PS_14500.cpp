#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;

int n, m, k;
int arr[500][500];

int dir[4][2] = {{0,1}, {1,0}, {-1,0}, {0,-1}};
int MAX = 0;

void DFS(int r, int c, int sum, int pr, int pc, int depth)
{
	 sum += arr[r][c];

	 if(depth==3)
	 {
	 if(MAX < sum)
	 {
	 MAX = sum;

	 //cout<< r <<" "<< c <<" "<< pr <<" "<< pc<<endl;
	 }
	 return;
	 }
	 else
	 {
	 for(int i=0; i<4; i++)
	 {
	 int nr = r+dir[i][0];
	 int nc = c+dir[i][1];

	 if(nr<0 || nr>=n || nc<0 || nc>=m) continue;
	 if(nr == pr && nc == pc) continue;

	 DFS(nr, nc, sum, r, c, depth+1);
	 }
	 }
}

int main()
{  
	 cin >> n >> m;

	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<m; j++)
	 {
	 cin >> k;
	 arr[i][j] = k;
	 }
	 }

	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<m; j++)
	 DFS(i,j, 0, -1, -1, 0);
	 }

	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<m; j++)
	 {
	 int MIN = 987654321;
	 int sum = arr[i][j];
	 for(int k=0; k<4; k++) //4번 더하고 제일 작은 값 빼기
	 {
	 int nr = i+dir[k][0];
	 int nc = j+dir[k][1];
	 int val = 0;
	 if(nr>=0 && nr<n && nc>=0 && nc<m) val = arr[nr][nc];
	 if(MIN > val) MIN = val;
	 sum += val;
	 }
	 sum -= MIN;
	 if(sum > MAX)
	 MAX = sum;
	 }
	 }
	 cout << MAX;
}
