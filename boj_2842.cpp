#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <queue>

using namespace std;

int n;
string s;
int village[50][50];
int level[50][50];
bool visited[50][50];
int my_r, my_c, my_level, r_start, r_end; 
int house; //전체 k 개수
int cur_min = 0; //이진탐색 결과 모든 집 방문이 가능한 피로도
bool isfind;
int minimum=987654321;
int maximum =0;

queue<pair<int, pair<int, int>>> q;
vector<int> levels;

int dir[8][2] = { {1,0}, {0,1}, {1,1}, {-1,0}, {0,-1}, {-1,-1}, {1,-1}, {-1,1} };

/* 받은 피로도를 만들 수 있는 모든 범위로 탐색 시도
고도 값은 1~100만 사이
*/
void CreatePair(int range)
{
	r_start = 0;
	r_end = 0;
	 isfind = false;

	 /* 구간 찾기
	 주어진 50*50 칸에서 가능한 범위만 체크하면 됨
	 2500칸의 레벨이 전부 다르다고 해봤자 구간의 경우의 수가 2500개임
	 나온 level들을 전부 줄세워서 idx 따라 방문하면 끝.
	 */

	for (int i = 0; i < levels.size(); i++) //모든 레벨에 대해서, 현재 레벨이 최소 레벨이라고 가정하고 돌려보기. => 2500번만 2500칸 완전탐색 하면 됨
	{ 
		r_start = levels[i];
		r_end = r_start + range; //r_end - r_start = range(=후보 피로도)

	 /* BFS로 완전탐색 해보자.
	 */
	 int cnt = 0;
	 q.push({my_level, { my_r, my_c }});
	 
	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<n; j++)
	 {
	 visited[i][j] = false;
	 }
	 }
	 
	 while(!q.empty())
	 {
	 int cur_level = q.front().first;
	 int cur_r = q.front().second.first;
	 int cur_c = q.front().second.second;
	 q.pop();

	 if(cur_level < r_start || cur_level > r_end || visited[cur_r][cur_c]) //지정한 범위 벗어났거나, 이미 방문한 정점이거나.
	 continue;

	 visited[cur_r][cur_c] = true; //정상적으로 도착할 수 있는 칸인 경우에만 true체크

	 if(village[cur_r][cur_c] == 2) //pop한 칸이 집이네?
	 {
	 cnt++; //집 찾은 개수 ++
	 if(cnt == house) //집을 다 방문했다
	 {
	 isfind = true; //이 피로도로 가능하다.
	 break;
	 }
	 }
	 
	 for (int i = 0; i < 8; i++)
	 {
	 int next_r = cur_r + dir[i][0];
	 int next_c = cur_c + dir[i][1];
	 if (next_r < 0 || next_r>n - 1 || next_c < 0 || next_c>n - 1) continue;

	 int next_level = level[next_r][next_c]; //에스파
	 
	 //일단 유효 범위면 push
	 q.push({next_level, {next_r, next_c}});
	 }
	 }

		if (isfind)
		{
	 cur_min = range;
			return;
		}
	}
}

void BinarySearch(int l, int r)
{
	if (l >= r) return;

	int mid = (l + r) / 2; //피로도 후보 
//cout << "L:"<<l << " MID:"<<mid <<" R:"<<r << " " <<"\n";
	CreatePair(mid); //피로도 후보로 가능한 범위 만들어서 다 돌려보기

	 if(mid==0)
	 {
	 cur_min = 0;
	 return;
	 }

	 if(isfind)
	    BinarySearch(l, mid); //더 작은 피로도로 갱신해봐
	 else
	    BinarySearch(mid+1, r); //더 큰 피로도로 시도해
}

int main()
{
	cin >> n;
	for (int i = 0; i < n; i++)
	{
		cin >> s;
		for (int j = 0; j < s.length(); j++)
		{
			if (s[j] == 'P')
			{
				village[i][j] = 1; //시작 위치는 1
				my_r = i;
				my_c = j;
			}
			else if (s[j] == 'K')
			{
				village[i][j] = 2; // 집의 위치는 2
				house++;
			}
		}
	}

	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			cin >> level[i][j];
	 levels.push_back(level[i][j]);

	 if(minimum > level[i][j])
	 minimum = level[i][j];
	 if(maximum < level[i][j])
	 maximum = level[i][j];
		}
	}
	my_level = level[my_r][my_c];
	 sort(levels.begin(), levels.end());

	//최대 피로도 차이 이상을 Binary Search 하면서 후보 피로도 선정
	//선정된 피로도를 이룰 수 있는 최소 최대 고도 쌍을 선정
	//선정된 기준에 맞춰 완전탐색
	//BinarySearch가 끝난 이후의 cand 피로도 값이 정답

	BinarySearch(0, maximum-minimum);
   
	 /* 답은 아무리 작아도 집과 우체국의 최대 피로도 차이 이상임
	 최대 피로도 차이 ~ 100만(고도 최대값) 사이를 binary search 하면서 적당한 후보값을 반환 log 100만
	 후보 고도 차이로 가능한 모든 쌍을 만들어서 테스트. 100만 * 2500 = 2500,000,000??
	 */

   cout << cur_min;
}
