#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <cmath>
#include <algorithm>
#include <string>

using namespace std;

int n, h, w, keys, ans; // <= 5000
string s;
int arr[102][102];
bool visit[102][102];
bool documentFound[102][102];
bool hasKey[26]; // 순서대로 A, B, C, ... 
int dir[4][2] = {{1,0}, {0,1}, {-1,0}, {0,-1}};

void DFS(int r, int c)
{
	 visit[r][c] = true;
	 /* 내 위치가
	 1. 열쇠인 경우
	 열쇠 획득 처리하고 계속 진행
	 2. 문인 경우
	 열쇠가 있는지 체크하고 진행
	 3. 서류인 경우
	 서류 먹고 계속 진행
	 4. 빈 공간인 경우
	 계속 진행
	 */
	 
	 if(arr[r][c] == -3 && !documentFound[r][c]) //서류인 경우
	 {
	 documentFound[r][c] = true;
	 ans += 1;
	 }
	 else if(arr[r][c] >= 30) //열쇠인 경우
	 {
	 if(!hasKey[arr[r][c]-'a'])
	 {
	 keys++; //새로운 키를 찾았다.
	 }
	 hasKey[arr[r][c]-'a'] = true;
	 }
	 else if(arr[r][c] >= 0) //문인 경우. 키가 있는 문인지 아닌지를 검사.
	 {
	 if(!hasKey[arr[r][c]]) //키가 없는 문
	 {
	 return; //돌아가
	 }
	 //키가 있다면 그냥 진행하면 돼
	 }

	 for(int i=0; i<4; i++)
	 {
	 int next_r = r + dir[i][0];
	 int next_c = c + dir[i][1];
	 if(next_r < 1 || next_r > h || next_c < 1 || next_c > w) continue;
	 if(visit[next_r][next_c]) continue;
	 if(arr[next_r][next_c] == -1) continue;

	 DFS(next_r, next_c);
	 }
}

int main()
{
	 int t;
	 cin >> t;
	 for(int test = 0; test < t; test ++)
	 {
	 cin >> h >> w;

	 //필요한 초기화 시작
	 ans = 0;
	 keys = 0;
	 for(int i=0; i<101; i++)
	 for(int j=0; j<101; j++)
	 {
	 visit[i][j] = false;
	 documentFound[i][j] = false;
	 }

	 for(int i=0; i<26; i++) hasKey[i] = false;
	 //필요한 초기화 끝.

	 for(int i=0; i<h; i++)
	 {
	 cin >> s;
	 for(int j=0; j<w; j++)
	 {
	 char c = s[j];
	 
	 if(c == '*')
	 {
	 arr[i+1][j+1] = -1; // 벽
	 }
	 else if(c == '.')
	 {
	 arr[i+1][j+1] = -2; // 빈 공간
	 }
	 else if(c == '$')
	 {
	 arr[i+1][j+1] = -3; //열쇠
	 }
	 else if(c >= 'a') //소문자 -> 열쇠
	 {
	 arr[i+1][j+1] = c;
	 }
	 else if(c >= 'A') //대문자 -> 문
	 {
	 arr[i+1][j+1] = c - 'A';
	 }
	 }
	 }
	 cin >> s;
	 if(s != "0")
	 {
	 for(int i=0; i<s.length(); i++)
	 {
	 hasKey[ s[i]-'a' ] = true;
	 keys++;
	 }
	 }

	 int prevKeys = keys;
	 while(true)
	 {
	 for(int i=0; i<=h; i++)
	 for(int j=0; j<=w; j++)
	 visit[i][j] = false;

	 //방문한 적 없고 벽이 아니면 일단 방문 시도
	 for(int i=1; i<=w; i++)
	 {
	 if(!visit[1][i] && arr[1][i] != -1) DFS(1, i);
	 if(!visit[h][i] && arr[h][i] != -1) DFS(h, i);
	 }
	 for(int i=1; i<=h; i++)
	 {
	 if(!visit[i][1] && arr[i][1] != -1) DFS(i, 1);
	 if(!visit[i][w] && arr[i][w] != -1) DFS(i, w);
	 }

	 if(prevKeys == keys) break; //완탐 이후 더 이상 새롭게 열쇠를 찾지 못하면 새로운 문서를 찾을 가능성이 없음
	 prevKeys = keys;
	 }

	 cout << ans << "\n";
	 }
}
