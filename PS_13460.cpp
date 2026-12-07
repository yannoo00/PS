#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;

int n, m, k;
int arr[10][10];
int dir[4][2] = {{-1,0},{0,1},{0,-1},{1,0}}; //상,우,좌,하
int r1, c1, r2, c2; //r1이 레드, r2는 블루
int MIN = 1987654321;

/* 1. 충돌 처리
2. 하나가 O에 도달했을 때 빠지는 처리. 
   (O...RB  에서 좌로 기울이면 RB 같이 빠지는 것)
*/

pair<int, int> Moving(int r, int c, int d, int other_r, int other_c) //(움직일 공의 위치, 움직이는 방향, 다른 공의 위치)
{
	 //dir[4][d] 더하면서 움직여
	 //움직이다가 '1'을 만나면 공 탈출
	 // '-1' 만나면 벽이라 더 이상 이동 못함
	 // other_r, other_c 만나도 stop
	 while(true)
	 {
	 int next_r = r + dir[d][0];
	 int next_c = c + dir[d][1];

	 if(arr[next_r][next_c] == -1) //벽
	 {
	 break;
	 }
	 else if(next_r == other_r && next_c == other_c) // 다른 공
	 {
	 break;
	 }
	 else if(arr[next_r][next_c] == 1) // 구멍
	 {
	 r = -1;
	 c = -1;
	 break;
	 }

	 //그냥 빈 공간이라면 다음 칸으로 이동
	 r = next_r;
	 c = next_c;
// cout << r << " " << c <<endl;
	 }

	 return {r, c};
}

void Tilting(int rr, int cr, int rb, int cb, int trial)
{
	 if(trial == 11 || trial >= MIN) //10번 했는데 통과 못했으면 실패 || 이미 더 짧은 경로로 갱신해놨으면 추가 시도 필요 없음
	 {
	 return;
	 }
	 int nr = 0, nc = 0, nr2 = 0, nc2 = 0;
	 pair<int, int> p;
	 //1. 우로 기울이기 (기울인 다음 두 공의 상태가 수정되고 그 상태로 Tilting 다시 호출)
	 if(cr > cb) //Red먼저
	 {
	 p = Moving(rr, cr, 1, rb, cb);
	 nr = p.first;
	 nc = p.second;
	 p = Moving(rb, cb, 1, nr, nc);
	 nr2 = p.first;
	 nc2 = p.second;
	 }
	 else
	 {
	 p = Moving(rb, cb, 1, rr, cr);
	 nr2 = p.first;
	 nc2 = p.second;
	 p = Moving(rr, cr, 1, nr2, nc2);
	 nr = p.first;
	 nc = p.second;
	 }
	 //이 방향으로 기울였더니 빨간 공이 나갔을 때
	 if(nr == -1 && nc == -1) //빨간 공 나감
	 {
	 if(nr2 != -1 && nc2 != -1)  //파란 공 안나감: 성공
	 {
	 if(MIN > trial)
	 MIN = trial;
	 return;
	 }
	 //파란 공도 나갔으면 실패 -> 이 방향은 생략하고 나머지 진행
	 }
	 else if(nr2 == -1 && nc2 == -1) // 빨간 공 안나가고 파란 공만 나간 경우
	 {
	 
	 }
	 else //아무 공도 안나갔으면 이 상태에서 다시 4방향으로 기울여 봐
	 Tilting(nr, nc, nr2, nc2, trial+1);
	 

	 //2. 좌로 기울이기
	 if(cr < cb) //Red 먼저
	 {
	 p = Moving(rr, cr, 2, rb, cb);
	 nr = p.first;
	 nc = p.second;
	 p = Moving(rb, cb, 2, nr, nc);
	 nr2 = p.first;
	 nc2 = p.second;
	 }
	 else
	 {
	 p = Moving(rb, cb, 2, rr, cr);
	 nr2 = p.first;
	 nc2 = p.second;
	 p = Moving(rr, cr, 2, nr2, nc2);
	 nr = p.first;
	 nc = p.second;
	 }
	 if(nr == -1 && nc == -1) //빨간 공 나감
	 {
	 if(nr2 != -1 && nc2 != -1)  //파란 공 안나감: 성공
	 {
	 if(MIN > trial)
	 MIN = trial;
	 return;
	 }
	 //파란 공도 나갔으면 실패 -> 이 방향은 생략하고 나머지 진행
	 }
	 else if(nr2 == -1 && nc2 == -1) // 빨간 공 안나가고 파란 공만 나간 경우
	 {
	 
	 }
	 else //아무 공도 안나갔으면
	 Tilting(nr, nc, nr2, nc2, trial+1);

	 //3. 위로 기울이기
	 if(rr < rb) // Red 먼저
	 {
	 p = Moving(rr, cr, 0, rb, cb);
	 nr = p.first;
	 nc = p.second;
	 p = Moving(rb, cb, 0, nr, nc);
	 nr2 = p.first;
	 nc2 = p.second;
	 }
	 else
	 {
	 p = Moving(rb, cb, 0, rr, cr);
	 nr2 = p.first;
	 nc2 = p.second;
	 p = Moving(rr, cr, 0, nr2, nc2);
	 nr = p.first;
	 nc = p.second;
	 }
	 if(nr == -1 && nc == -1) //빨간 공 나감
	 {
	 if(nr2 != -1 && nc2 != -1)  //파란 공 안나감: 성공
	 {
	 if(MIN > trial)
	 MIN = trial;
	 return;
	 }
	 //파란 공도 나갔으면 실패 -> 이 방향은 생략하고 나머지 진행
	 }
	 else if(nr2 == -1 && nc2 == -1) // 빨간 공 안나가고 파란 공만 나간 경우
	 {
	 
	 }
	 else //아무 공도 안나갔으면
	 Tilting(nr, nc, nr2, nc2, trial+1);

	 //4. 아래로 기울이기
	 if(rr > rb)
	 {
	 p = Moving(rr, cr, 3, rb, cb);
	 nr = p.first;
	 nc = p.second;
	 p = Moving(rb, cb, 3, nr, nc);
	 nr2 = p.first;
	 nc2 = p.second;
	 }
	 else
	 {
	 p = Moving(rb, cb, 3, rr, cr);
	 nr2 = p.first;
	 nc2 = p.second;
	 p = Moving(rr, cr, 3, nr2, nc2);
	 nr = p.first;
	 nc = p.second;
	 }
	 if(nr == -1 && nc == -1) //빨간 공 나감
	 {
	 if(nr2 != -1 && nc2 != -1)  //파란 공 안나감: 성공
	 {
	 if(MIN > trial)
	 MIN = trial;
	 return;
	 }
	 //파란 공도 나갔으면 실패 -> 이 방향은 생략하고 나머지 진행
	 }
	 else if(nr2 == -1 && nc2 == -1) // 빨간 공 안나가고 파란 공만 나간 경우
	 {
	 
	 }
	 else //아무 공도 안나갔으면
	 Tilting(nr, nc, nr2, nc2, trial+1);
}

int main()
{  
	 cin >> n >> m;

	 string s;

	 for(int i=0; i<n; i++)
	 {
	 cin >> s;
	 for(int j=0; j<m; j++)
	 {
	 if(s[j] == '#') //벽
	 {
	 arr[i][j] = -1;
	 }
	 else if(s[j] == '.') // 빈공간
	 {
	 continue; //0으로 냅두기
	 }
	 else if(s[j] == 'B')
	 {
	 //arr[i][j] = 2;
	 r2 = i;
	 c2 = j;
	 }
	 else if(s[j] == 'R')
	 {
	 //arr[i][j] = 1;
	 r1 = i;
	 c1 = j;
	 }
	 else if(s[j] == 'O') //탈출구
	 {
	 arr[i][j] = 1;
	 }
	 }
	 }

	 Tilting(r1, c1, r2, c2, 1);

	 if(MIN == 1987654321)
	 cout << -1;
	 else
	 cout << MIN ;
}
