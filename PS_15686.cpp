#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;

int MIN = 987654321;
int n, m, tmp, ans;
int arr[50][50];
vector<pair<int, int>> chickenShop;
vector<pair<int, pair<int, int>>> home;
vector<int> cand;
int chickenSize, homeSize;

void Recursion(int idx, int size)
{
	 if(size == m) // calc dist
	 {
	 for(int i=0; i<homeSize; i++) home[i].first = 987654321; //initialize dist

	 for(int i=0; i<m; i++)
	 {
	 //각 치킨집이 최저 거리일 때를 기준으로 모든 집의 치킨거리를 계산. 더 작은 치킨 거리가 나오면 갱신
	 int chickenRow = chickenShop[cand[i]].first;
	 int chickenCol = chickenShop[cand[i]].second;

	 for(int j=0; j<homeSize; j++)
	 {
	 int homeRow = home[j].second.first;
	 int homeCol = home[j].second.second;
	 int newDist = abs(chickenRow - homeRow) + abs(chickenCol - homeCol);

	 if(newDist < home[j].first) home[j].first = newDist;
	 }
	 }

	 ans = 0;
	 for(int i=0; i<homeSize; i++)
	 {
	 ans += home[i].first;
	 }
	 if(ans < MIN) MIN = ans;

	 return;
	 }

	 for(int i=idx+1; i<chickenSize; i++) // choose chicken shop
	 {
	 cand.push_back(i);
	 Recursion(i, size+1);
	 cand.pop_back();
	 }
}

int main()
{  
	 cin >> n >> m;

	 for(int i=0; i<n; i++)
	 {
	 for(int j= 0; j<n; j++)
	 {
	 cin >> tmp;
	 arr[i][j] = tmp;

	 if(tmp == 1)
	 {
	 home.push_back({987654321, {i, j}});
	 }
	 else if(tmp == 2)
	 {
	 chickenShop.push_back({i, j});
	 }
	 }
	 }

   chickenSize = chickenShop.size();
   homeSize = home.size();

for(int i=0; i<chickenSize; i++)
{
	 cand.push_back(i);
	 Recursion(i, 1);
	 cand.pop_back();
}

	 cout << MIN;
}
