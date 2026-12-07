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

int n, temp, my_r, my_c, my_size, total_time, counter;
int arr[21][21]; // 최대 400개 요소.
int dist[21][21];
int dir[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};

queue<pair<int, pair<int, int>>> q; //탐색을 위한 큐(방문하는 좌표마다 배치)

int main(void)
{   
	 cin >> n;
	 my_size = 2;

	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<n; j++)
	 {
	 cin >> temp;
	 arr[i][j] = temp;
	 if(temp == 9)
	 {
	 my_r = i;
	 my_c = j;
	 }
	 }
	 }
	 
	 //물고기가 있는 칸 중 가깝고 -> 행 값이 작고 -> 열 값이 작은 순서로 이동.
	 
	 /* 현재 그래프 상태에서 모든 물고기에 대한 최단거리 구하고, 그 거리 기반으로 가장 가까운 && 먹을 수 있는 물고기에게로 이동. -> 이 과정 반복
	 
	 *** 최단거리 어떻게 구하는 방법: while, queue이용해서 완화하면서 찾기?  *** * 1. 먹을 수 있는 물고기가 없다면 종료한다.
	 ** 1-1. 물고기 목록을 유지해야함.
	 먹었을 때 제거하고 존재하는지 체크하기 용이해야함.
	 vector에 위치 모두 담아두고, array에도 따로 표현해두고.
	 제거 체크 모두 array로 쉽게 할 수 있다.
	 먹을 수 있는 생선을 queue에 담아두기.
	 * 2. 9가 위치한 곳에서 부터 < 현재 위치, 현재 위치까지 오는데 든 비용 > 저장하면서 계속 탐색
	 * 3. 이동할 수 있는 구역 : size 이하인 구역
	 * 4. 일단 size 이하인 구역은 모두 방문하면서 완화.(출발지가 이동하므로 최단거리도 매번 달라짐)
	 * 5. 방문한 구역이 eadible인 경우 <거리와 위치>를 push한다.
	 * 6. 탐색이 끝난 이후 eadible queue에서 가장 거리가 작은 위치로 9를 이동한다. size를 키우기 위해 필요한 cost를 채운다.
	 * 7. 1의 과정을 반복한다.

	 */

	 while(true)
	 {
	 int nearest_fish = 987654321;
	 bool isFish = false;

	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<n; j++)
	 {
	 dist[i][j] = 987654321; // 거리를 MAX로 초기화
	 }
	 }

	 q.push({0, {my_r, my_c}}); //현재 위치 push
	 dist[my_r][my_c] = 0; //내가 있는 위치는 거리 0.
	 arr[my_r][my_c] = 0; //내가 있는 자리는 빈칸처리.

	 while(!q.empty())
	 {
	 int cur_r = q.front().second.first;
	 int cur_c = q.front().second.second;
	 int cur_dist = q.front().first;

	 q.pop();

	 for(int i=0; i<4; i++) //상하좌우 탐색
	 {
	 int next_r = cur_r + dir[i][0];
	 int next_c = cur_c + dir[i][1];
	 
	 if(next_r < 0 || next_r >= n || next_c < 0 || next_r >= n) continue; //범위 밖이면 건너뛰기
	 if(arr[next_r][next_c] > my_size) continue; //지나갈 수 없는 위치(더 큰 물고기)라면 건너뛰기

	 int next_dist = cur_dist + 1;

	 if(dist[next_r][next_c] > next_dist) //현재 경로로 찾은 거리가 기존 거리보다 짧다면
	 {
	 dist[next_r][next_c] = next_dist; //거리 갱신
	 if(arr[next_r][next_c] > 0 && arr[next_r][next_c] < my_size && next_dist < nearest_fish) //먹을 수 있는 생선, 가장 가까운 거리
	 {
	 nearest_fish = next_dist; //현재 가장 가까운 먹을 수 있는 생선까지의 거리
	 isFish = true; //먹을 수 있는 생선이 한 마리라도 있음
	 }
	 q.push({next_dist, {next_r, next_c}}); //갱신된 거리를 기반으로 더 갱신할 수 있도록 push(근데 이미 발견됐던 곳이 다시 갱신되지는 않는다)
	 }
	 }
	 }

	 if(!isFish) break; //먹을 수 있는 생선이 하나도 없는 경우 반복문 탈출

// cout << "!dist~\n";
// for(int i=0; i<n; i++)
// {
//     for(int j=0; j<n; j++)
//     {
//         cout<< dist[i][j] << " ";
//     }
//     cout << "\n";
// }
// cout << "~dist. \n";

	 //현재 물고기 위치 기준 그래프 갱신 과정이 끝남.
	 //갱신한 dist중에서 가장 가까운 먹을 수 있는 물고기를 먹어야 함
	 //먹을 수 있는 물고기 중 가장 가까운 맥스를 유지해야함.

	 bool found = false;
	 for(int i=0; i<n; i++) //처음 만나는 먹을 수 있는 물고기가 조건상 가장 가까운 물고기
	 {
	 for(int j=0; j<n; j++)
	 {
	 if(arr[i][j] > 0 && dist[i][j] == nearest_fish && arr[i][j] < my_size)
	 {
	 counter++; // 먹은 양 +1
	 //arr[my_r][my_c] = 0; //내 자리 빈칸처리
	 //arr[i][j] = 0; //먹은 자리 빈칸처리
	 total_time += dist[i][j]; //이동한 거리만큼 추가
	 my_r = i;
	 my_c = j;

	 if(counter == my_size) //충분히 먹었다면
	 {
	 my_size++; //사이즈 키우고
	 counter = 0; //카운터 초기화
	 }
	 found = true;
	 break;
	 }
	 }
	 if(found) break;
	 }
	 //이동 & 먹기 완료. 이제 다시 새로운 위치에서부터 탐색 시작

// for(int i=0; i<n; i++)
// {
//     for(int j=0; j<n; j++)
//     {
//         cout << arr[i][j] <<" ";
//     }
//     cout << "\n";
// }

	 }

	 cout << total_time;
}
