#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;

typedef pair<int, int> pii;
typedef pair<int, pii> pipii;

int n, MIN;
int arr[21][21];
bool fusion[21][21];
int dir[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}}; //상하좌우

//r,c를 받아 direction 방향으로 이동 가능한 끝까지 움직이는 함수
	 //합쳐지기 전에 이미 합쳐진 자리인지 확인 할 것
pipii Moving(int r, int c, int direction, int state[21][21])
{
	 int val = state[r][c]; //이동하기 전 원래 값
	 while(true)
	 {
	 int new_r = r + dir[direction][0];
	 int new_c = c + dir[direction][1];
	 
	 //다른 값을 만나거나, 경계면 일단 stop
	 if(new_r<0 || new_r > n-1 || new_c <0 || new_c > n-1) break;

	 if(state[new_r][new_c] != 0) //0이 아닌 다른 값
	 {
	 //나랑 같은 값 && 합쳐진 적 없는 값이면 합치기
	 if(state[new_r][new_c] == val && !fusion[new_r][new_c])
	 {
	 fusion[new_r][new_c] = true;
	 return {state[new_r][new_c] * 2, {new_r, new_c}};
	 }
	 else //나랑 다른 값이거나 이미 합쳐진 값이라면.
	 {
	 break;
	 }
	 }
	 r = new_r;
	 c = new_c;
	 }

	 return {val, {r, c}};
}

//움직일 direction으로 더 가까운 애들부터 Moving으로 움직이기
//움직인 판의 상태를 전달해야함 
/* 배열을 ptr로 받는다. 
	 매 함수 호출마다 배열 새로 만들고 이동에 따라 값을 채워서 다음 함수에 전달한다.
	 origin은 그대로 냅두고 newState에 이동을 반영하는 것.
*/
void Trial(int depth, int state[21][21])
{
	 if(depth == 5) return;

	 //원래 상태 복사해둘 이차원 배열
	 int newState[21][21] = {0,};

	 //상
	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<n; j++)
	 {
	 newState[i][j] = state[i][j];
	 fusion[i][j] = false;
	 }
	 }
	 for(int i=0; i<n; i++) // 행 값이 작은 애들부터 움직이기
	 {
	 for(int j=0; j<n; j++)
	 {
	 if(!state[i][j]) continue; //빈 칸이면 처리할거 없음
	 
	 pipii newLoca = Moving(i, j, 0, newState);
	 int val = newLoca.first;
	 int nr = newLoca.second.first;
	 int nc = newLoca.second.second;

	 newState[i][j] = 0; //원래 있던 곳에서 이동하니까 빈 값 처리
	 newState[nr][nc] = val; //새로운 곳, 새로운 값 (기존과 동일할 수 있음)
	 if(val > MIN) MIN = val;
	 }
	 }
	 Trial(depth+1, newState);

	 //하
	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<n; j++)
	 {
	 newState[i][j] = state[i][j];
	 fusion[i][j] = false;
	 }
	 }
	 for(int i=n-1; i>=0; i--) //행 값이 큰 애들부터 움직이기
	 {
	 for(int j=0; j<n; j++)
	 {
	 if(!state[i][j]) continue; //빈 칸이면 처리할거 없음

	 pipii newLoca = Moving(i, j, 1, newState);
	 int val = newLoca.first;
	 int nr = newLoca.second.first;
	 int nc = newLoca.second.second;

	 newState[i][j] = 0; //원래 있던 곳에서 이동
	 newState[nr][nc] = val;
	 
	 if(val > MIN) MIN = val;
	 }
	 }
	 Trial(depth+1, newState);

	 //좌
	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<n; j++)
	 {
	 newState[i][j] = state[i][j];
	 fusion[i][j] = false;
	 }
	 }
	 for(int j=0; j<n; j++) // 열 값이 작은 애들부터
	 {
	 for(int i=0; i<n; i++)
	 {
	 if(!state[i][j]) continue; //빈 칸이면 처리할거 없음

	 pipii newLoca = Moving(i, j, 2, newState); //newSate가 복사되는데 어차피 newState를 한 요소 이동할 때마다 갱신하면서 전달하니까 괜찮다
	 int val = newLoca.first;
	 int nr = newLoca.second.first;
	 int nc = newLoca.second.second;
	 
	 newState[i][j] = 0; //원래 있던 곳에서 이동
	 newState[nr][nc] = val;
//cout << nr <<" " << nc << " " << val << endl;
	 
	 if(val > MIN) MIN = val;
	 }
	 }
	 Trial(depth+1, newState);
//cout << "MIN:" << MIN <<endl;

	 //우
	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<n; j++)
	 {
	 newState[i][j] = state[i][j];
	 fusion[i][j] = false;
	 }
	 }
	 for(int j = n-1; j >= 0; j -- ) // 열 값이 큰 애들부터
	 {
	 for(int i=0; i<n; i++)
	 {
	 if(!state[i][j]) continue; //빈 칸이면 처리할거 없음

	 pipii newLoca = Moving(i, j, 3, newState);
	 int val = newLoca.first;
	 int nr = newLoca.second.first;
	 int nc = newLoca.second.second;

	 newState[i][j] = 0; //원래 있던 곳에서 이동
	 newState[nr][nc] = val;
//cout << nr <<" " << nc << " " << val << endl;

	 if(val > MIN) MIN = val;
	 }
	 }
	 Trial(depth+1, newState);
//cout << "MIN:" << MIN <<endl;
}

int main()
{  
	 cin >> n;

	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<n; j++)
	 {
	 cin >> arr[i][j];
	 if(MIN < arr[i][j]) MIN = arr[i][j];
	 }
	 }

	 Trial(0, arr);
	 
	 cout << MIN;
}
