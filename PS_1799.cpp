#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>
#include <string>

using namespace std;

int arr[11][11];
int visitR[30]; //sum. 우측 위에서 내려오는 대각선. (1,1)이 첫번째. 이 대각선 기준으로 시작. (합이 2~20)
int visitL[30]; //diff. 좌측 위에서 내려오는 대각선. r - c가 -9 부터 9까지. +10 해서 저장하자.

int n, MAX, limit;

/* sum은 대각선 번호로, r+c를 의미
*/
void Recursion(int sum, int cnt)
{
	 if(sum == limit) //limit = n*2+1.
	 {
	 MAX = max(MAX, cnt);
	 return;
	 }
	  //if(MAX > cnt + (n*2 - sum +1)) return; //현재까지 둔 비숍 + 앞으로 모든 대각에 비숍을 하나씩 둔다고 해도 MAX보다 작으면 볼 필요 없어
		if(MAX >= cnt + (n*2 - sum +1)) return; //현재까지 둔 비숍 + 앞으로 모든 대각에 비숍을 하나씩 둔다고 해도 MAX보다 작으면 볼 필요 없어
	 if(visitR[sum]) return;

	 Recursion(sum+1, cnt); //아무 칸에도 안 두는 경우 -> 아무것도 true처리 할 필요 없음

	 //현재 대각선에 해당하는 모든 칸에 비숍 둬 보기 (가능한 경우)
	 if(sum <= n+1)
	 {
	 for(int r=1; r <= n; ++r)  //가운데 대각선 까지는 행 1부터 시작
	 {
	 int c = sum - r;
	 if(!c) break;
	 int diff = r - c + 10; //오프셋으로 음수 인덱스 막기
	 
	 if(visitL[diff]) continue; //이 대각선에 이미 다른 비숍이 있다
	 if(!arr[r][c]) continue; //비숍을 놓기 불가능한 곳인 경우
	 
	 visitL[diff] = true; // 현재 r, c에 해당하는 대각선은 visit 처리
	 visitR[sum] = true;
	 
	 Recursion(sum+1, cnt+1); // R대각선의 모든 칸 중에서 하나에 비숍을 두고, 다음 R대각선으로 이동
	 
	 visitL[diff] = false;
	 visitR[sum] = false;
	 }
	 }
	 else
	 {
	 for(int r = n; r >= 1; --r)  //가운데 대각선 까지는 행 1부터 시작
	 {
	 int c = sum - r;
	 if(c>n) break;
	 int diff = r - c + 10; //오프셋으로 음수 인덱스 막기
	 
	 if(visitL[diff]) continue; //이 대각선에 이미 다른 비숍이 있다
	 if(!arr[r][c]) continue; //비숍을 놓기 불가능한 곳인 경우
	 
	 visitL[diff] = true; // 현재 r, c에 해당하는 대각선은 visit 처리
	 visitR[sum] = true;
	 
	 Recursion(sum+1, cnt+1); // R대각선의 모든 칸 중에서 하나에 비숍을 두고, 다음 R대각선으로 이동
	 
	 visitL[diff] = false;
	 visitR[sum] = false;
	 }
	 }
}

int main()
{
	 cin >> n;

	 for(int i=1; i<=n; ++i)
	 {
	 for(int j=1; j<=n; ++j)
	 {
	 cin >> arr[i][j] ; // 1은 비숍 설치 가능, 0은 불가능
	 }
	 }
	 
	 limit = n*2+1;
	 Recursion(2, 0);
	 cout << MAX;

	 return 0;
}
