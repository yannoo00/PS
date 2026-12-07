#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int n, m; //행, 열
int arr[50][50]; //보드
int movable[50][50]; //이 배열에 움직일 수 있는 최대 값을 저장
bool visited[50][50]; //이번 경로에서 방문한 곳인지 체크
int dir[4][2] = { {1,0},{0,1},{-1,0},{0,-1} };

int Recursion(int r, int c) //r, c에서 앞으로 몇 번 더 이동할 수 있는지 return
{
	 if (r < 0 || r > n - 1 || c < 0 || c > m - 1 || arr[r][c] == -1)	//범위 벗어났거나 구멍인 경우
	{
		return 0;
	}
	if (visited[r][c]) //이미 방문한 적 있는 칸(무한 방문 가능)
	{
		cout << -1;
		exit(0);
	}
	 if(movable[r][c]!=-1)
	 {
	 return movable[r][c];
	 }

	 ////////////////////////////////////////////////////////////////////////////////////////////////

	int val = arr[r][c];
	visited[r][c] = true;
	for (int i = 0; i < 4; i++) //갈 수 있는 방향에 대한 호출
	{
		int next_r = r + dir[i][0]*val; //네 방향으로 x만큼 이동
		int next_c = c + dir[i][1]*val;

	 movable[r][c] = max(Recursion(next_r, next_c)+1, movable[r][c]); //((가서 이동할 수 있는 값 + 가는 값), (현재 movable))
	}//4방향 이동 끝

	visited[r][c] = false;
	return movable[r][c];
}

int main()
{
	cin >> n >> m;
	string s;
	for (int i = 0; i < n; i++)
	{
		cin >> s;
		for (int j = 0; j < m; j++)
		{
			if (s[j] == 'H')
				arr[i][j] = -1; //hole
			else
				arr[i][j] = s[j]-'0';
	 //movable[i][j] = -1;
		}
	}

	 for(int i=0; i<50; i++)
	 {
	 for(int j=0; j<50; j++)
	 {
	 movable[i][j] = -1;
	 }
	 }

	cout << Recursion(0, 0);

}
