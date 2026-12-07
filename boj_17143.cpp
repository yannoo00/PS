#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>
#include <string>

using namespace std;

typedef pair<int, int> pii;
typedef pair<pii, pii> ppiipii;

int r, c, m, rs, cs, speed, direction, z, ans, lastSpeed, sR, sC;
int arr[101][101];
bool isAlive[10001];
int dir[4][2] = {{-1,0}, {1,0}, {0,1}, {0,-1}}; //상 하 "우" 좌

vector<pair<int, ppiipii>> sharks; //z, {r, c} {spped, dir}
vector<pii> cand[101][101]; //{size, idx}

pii Moving(int cur_r, int cur_c, int next_r, int next_c)
{
//cout <<"called "<< next_r << "," << next_c <<"      lastSpeed: " << lastSpeed <<endl;    
	 //이 함수가 호출되었을 때 next location의 r 또는 c는 경계를 벗어났음.
	 int prevSpeed = lastSpeed;
	 if(next_r < 1)
	 {
	 next_r = 1;
	 lastSpeed -= (cur_r - 1);
	 direction = 2;
	 }
	 else if(next_r > r)
	 {
	 next_r = r;
	 lastSpeed -= (r - cur_r);
	 direction = 1;
	 }
	 else if(next_c < 1) //왼쪽으로 너무갔어. 왼쪽 끝에 두고 방향 오른쪽으로
	 {
	 next_c = 1;
	 lastSpeed -= (cur_c - 1);
//cout << cur_c - 1 <<endl;
	 direction = 3;
	 }
	 else if(next_c > c) //오른쪽으로 너무 갔을 때. 오른쪽 끝에 두고 방향 왼쪽으로.
	 {
	 next_c = c;
	 lastSpeed -= (c - cur_c);
	 direction = 4;
	 }
	 //경계에 위치했을 때의 좌표값으로 현재 위치 변경
	 cur_r = next_r;
	 cur_c = next_c;

	 if(lastSpeed > 0) //남은 속도 처리(바뀐 방향대로)
	 {
	 next_r = next_r + (dir[direction-1][0]*lastSpeed);
	 next_c = next_c + (dir[direction-1][1]*lastSpeed);

	 //남은 속도만큼 이동했는데 또 범위 넘었다면 경계 위치에서 다시 Moving 호출
	 if(next_r > r || next_r < 1 || next_c > c || next_c < 1)
	 {
	 return Moving(cur_r, cur_c, next_r, next_c);
	 }
	 else // 좌우 이동중인데 경계에 닿았다면 우좌로 변경. 상하 운동중인데 경계에 닿았다면 하상으로 변경.
	 {
	 if(direction <= 2) //상하
	 {
	 if(next_r == 1) direction = 2;
	 else if(next_r == r) direction = 1;
	 }
	 else if(direction >= 3) //우좌
	 {
	 if(next_c == 1) direction = 3; //좌측 끝에 닿았으면 우
	 else if(next_c == c) direction = 4; //우측 끝에 닿았으면 방향 좌
	 }
	 }
	 }

//cout << "final idx: " << next_r <<"," <<next_c << endl;    
//남은 속도 처리한 최종 좌표 리턴
	 return {next_r, next_c};
}

int main()
{
	 cin >> r >> c >> m;
	 sharks.push_back({0, {{0 ,0}, {0, 0}}}); //idx 0 채워놓기 (1부터 시작)

	 for(int i=0; i<m; ++i)
	 {
	 cin >> rs >> cs >> speed >> direction >> z;

	 arr[rs][cs] = i+1;

	 sharks.push_back({z, {{rs, cs}, {speed, direction}}});
	 isAlive[i+1] = true;
	 }

	 //낚시왕 이동
	 for(int cur_col=1; cur_col<=c; ++cur_col)
	 {
	 //매 초 지날 때마다 cand초기화
	 for(int i=1; i<=r; ++i)
	 {
	 for(int j=1; j<=c; ++j)
	 {
	 cand[i][j].clear();
	 }
	 }

	 //1. cur_col 이고 row값이 가장 작은 상어 잡기
	 for(int i=1; i<=r; ++i)
	 {
	 int shark_idx = arr[i][cur_col]; //낚시왕이 서 있는 열 모두 검사(땅에 가까운 순서로)
	 if(shark_idx != 0 && isAlive[shark_idx]) //이 위치에 살아있는 상어가 있다면
	 {
	 isAlive[shark_idx] = false;
	 ans += sharks[shark_idx].first;
	 break; //가장 땅에 가까이 있는 상어 잡고 stop
	 }
	 }

	 //2. 상어 이동
	 for(int i=1; i<=m; i++) //모든 살아있는 상어에 대해서 반복
	 {
	 if(!isAlive[i]) continue; //살아있는 녀석만 처리
	 int sSize = sharks[i].first;
	 sR = sharks[i].second.first.first;
	 sC = sharks[i].second.first.second;
	 speed = sharks[i].second.second.first;
	 direction = sharks[i].second.second.second;

//cout << "\nshark Idx : " << i << " " << "origin : " << sR <<", "<< sC <<"\n" <<endl;

	 //direction에 따라서 r 또는 c 에 -1
	 int M{0};
	 if(direction >= 3)  M = (c-1)*2; //c-1*2 만큼 움직이게 되면 원위치로 돌아옴 -> 이 값으로 나눈 나머지만 처리하면 된다.
	 else                M = (r-1)*2;
	 lastSpeed = speed%M;

	 //이제 lastSpeed만큼 이동하면 최대 2번 경계에 닿게 된다
	 int next_r = sR + (dir[direction-1][0]*lastSpeed);
	 int next_c = sC + (dir[direction-1][1]*lastSpeed);

	 //next 좌표가 경계를 넘는지 검사
	 if(next_r<1 || next_r>r || next_c<1 || next_c>c)
	 {
	 pii nextLoca = Moving(sR, sC, next_r, next_c); //여기서 넘기는 next 좌표는 경계 초과한 값
	 next_r = nextLoca.first;
	 next_c = nextLoca.second;
	 }
	 else //경계를 넘진 않았지만 경계에 걸린 경우 방향을 반대로 바꿔줘야함
	 {
	 if(direction <= 2) //상하 운동중이었다
	 {
	 if(next_r == 1) direction = 2;
	 else if(next_r == r) direction = 1;
	 }
	 else if(direction >= 3) //우좌 운동중이었다
	 {
	 if(next_c == 1) direction = 3; //좌측 끝에 닿았으면 우
	 else if(next_c == c) direction = 4; //우측 끝에 닿았으면 방향 좌
	 }
	 }
	 
	 sR = next_r;
	 sC = next_c;
	 cand[sR][sC].push_back({sSize, i});  //이동 끝난 좌표로 상어 푸시(아직까진 후보)

	 //상어 정보 업데이트 - 위치, 방향
	 sharks[i].second.first.first    = sR;
	 sharks[i].second.first.second   = sC;
	 sharks[i].second.second.second  = direction;
	 }

	 //모든 상어가 이동을 마친 후 겹친 상어 처리(한 자리에 한 상어만 남기고 나머지는 사망처리)
	 for(int i=1; i<=r; ++i)
	 {
	 for(int j=1; j<=c; ++j)
	 {
	 pii maxShark = {0,0};
	 for(int k=0; k<cand[i][j].size(); ++k) //이 위치에 존재하는 모든 상어 중 가장 큰 상어만 살아남는다.
	 {
	 int curSize = cand[i][j][k].first;
	 int curIdx = cand[i][j][k].second;

	 if(maxShark.first < curSize) //내가 지금까지 제일 커
	 {
	 isAlive[maxShark.second] = false; //원래 상어 잡아먹고

	 maxShark.first = curSize;
	 maxShark.second = curIdx; //새 상어가 차지한다
	 }
	 else
	 {
	 isAlive[curIdx] = false; //원래 있던 애보다 내가 적으면 내가 죽는다.
	 }
	 }
	 arr[i][j] = maxShark.second;
	 }
	 }

	 }
	 
	 cout << ans;
}
