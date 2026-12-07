#include <iostream>
#include <string.h>
#include <vector>
#include <queue>

using namespace std;

int n, tmp, student;
int seat[20][20];
vector<int> likedStudent[401];
vector<int> students;

int dir[4][2] = {{1,0}, {0,1}, {-1,0}, {0,-1}};

int main()
{  
	 cin >> n;

	 for(int i=0; i< n*n ; i++)
	 {
	 cin >> student;
	 students.push_back(student);

	 for(int j=0; j<4; j++)
	 {
	 cin >> tmp;
	 likedStudent[student].push_back(tmp);
	 }
	 }

	 for(int idx = 0; idx < n*n ; idx++) //모든 학생들을 순서대로 처리
	 {
	 int cur_student = students[idx];
	 int MAX_LS {-1}, MAX_blank {-1};
	 int cand_r {0}, cand_c {0};

	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<n; j++) //모든 칸을 순회하면서 인접한 좋아하는 사람 수와 빈 칸의 수를 센다.
	 {
	 if(seat[i][j] != 0) continue;

	 int LS {0};
	 int blank {0};

	 for(int k=0; k<4; k++) //i,j의 인접한(4방향) 좌석 검사
	 {
	 int next_r = i+dir[k][0];
	 int next_c = j+dir[k][1];

	 if(next_r < 0 || next_r > n-1 || next_c < 0 || next_c > n-1) continue; //경계 밖일 때

	 if(seat[next_r][next_c] == 0) //빈 자리일 때
	 {
	 blank++;
	 continue;
	 }

	 for(int l = 0; l<4; l++) //좋아하는 사람이 있는지 검사. 좋아하는 사람 4명씩 push 했으니 cur_student는 무조건 좋아하는 사람 4명 가진게 맞음
	 {
	 if(seat[next_r][next_c] == likedStudent[cur_student][l])
	 {
	 LS++;
	 break;
	 }
	 }
	 }

	 // 네 방향에 대해서 좋아하는 사람의 수와 빈 칸의 수를 모두 셌다.
	 // 인접한 좌석에 좋아하는 사람이 가장 많은, 그게 같다면 빈 칸이 가장 많은 자리를 갱신
	 if(MAX_LS < LS)
	 {
	 MAX_LS = LS;
	 MAX_blank = blank;
	 cand_r = i;
	 cand_c = j;
	 }
	 else if(MAX_LS == LS && MAX_blank < blank)
	 {
	 MAX_blank = blank;
	 cand_r = i;
	 cand_c = j;
	 }
	 }
	 } //한 학생을 기준으로 모든 칸을 돌면서 MAX_LS와 MAX_blank를 구했음.

	 //(0,0)에서 (n-1,n-1)까지 순서대로 검사했으므로 가장 먼저 MAX값들을 갱신한 i,j가 3번 조건을 만족시킴
	 seat[cand_r][cand_c] = cur_student;
	 } //학생 배치 끝

//cout << "ok";

	 //만족도 계산
	 int ans {0};
	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<n; j++)
	 {
	 int satisfyPoint {0};
	 int cur_student = seat[i][j]; // seat 어딘가에 0이 들어간다는건데...
	 for(int k=0; k<4; k++)
	 {
	 int next_r = i+dir[k][0];
	 int next_c = j+dir[k][1];
	 if(next_r<0 || next_r>n-1 || next_c<0 || next_c>n-1) continue;

	 for(int l=0; l<likedStudent[cur_student].size(); l++) //여기서 likedStudent[cur_student].size()가 4가 아닐 수 있다? 어떻게?
	 {
	 if(seat[next_r][next_c] == likedStudent[cur_student][l])
	 {
	 satisfyPoint ++;
	 }
	 }
	 }
	 if(satisfyPoint == 1)
	 ans += 1;
	 else if(satisfyPoint == 2)
	 ans += 10;
	 else if(satisfyPoint == 3)
	 ans += 100;
	 else if(satisfyPoint == 4)
	 ans += 1000;
	 }
	 }
	 cout << ans;
}
