#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

typedef pair<int, int> pii;

int n;
vector<pii> nodes;
vector<int> LIS;

int main()
{  
	 ios::sync_with_stdio(false);
	 cin.tie(nullptr);
	 
	 nodes.push_back({0, 0});

	 cin >> n;
	 int num, s, e;
	 for(int i=1; i<=n; ++i)
	 {
	 cin >> num >> s >> e;
	 nodes.push_back({s, -e}); // s 오름차순, e 내림차순으로 정렬
	 }
	 sort(nodes.begin()+1, nodes.end()); // 시작 범위 오름차순, 끝나는 범위 내림차순으로 정렬

	 LIS.push_back(-nodes[1].second); //일단 첫번째 값 푸시
	 int prev_s {nodes[1].first};
	 int prev_e {-nodes[1].second};
	 for(int i=2; i<=n; ++i)
	 {
	 s = nodes[i].first; //활동범위 시작
	 e = -nodes[i].second; //활동범위 끝
	 
	 if(prev_s == s && prev_e == e) //중복된 활동 범위를 갖는 동물이 있으면 무시
	 {
	 continue;
	 }

	 int idx = upper_bound(LIS.begin(), LIS.end(), e, greater<int>()) - LIS.begin(); //e 미만인 값들 중 첫번째 값

	 int len = LIS.size();
	 if(idx == len) //나 미만인 값이 없다.
	 {
	 LIS.emplace_back(e);
	 }
	 else
	 {
	 LIS[idx] = e;
	 }

	 prev_s = s;
	 prev_e = e;
	 }

	 cout << static_cast<int>(LIS.size());

	 return 0;
}
