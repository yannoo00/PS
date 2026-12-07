#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n, cnt;
bool visited[15]; //열 방문 여부
bool visitedL[50]; //좌상 대각선 방문여부
bool visitedR[50]; //우 상향 대각선 방문여부

void Recursion(int r)
{
	if (r == n) // n개의 퀸을 배치했다
	{
		cnt++;
		return;
	}

	for (int c = 0; c < n; c++) //어떤 열에 둘까.
	{
		if (visited[c] || visitedL[r-c+n] || visitedR[r+c]) continue;

		visited[c] = true;
		visitedL[r - c + n] = true;
		visitedR[r + c] = true;
		Recursion(r + 1);
		visited[c] = false;
		visitedL[r - c + n] = false;
		visitedR[r + c] = false;
	}
}

int main()
{
	cin >> n;

	Recursion(0);
	
	cout << cnt;

}
