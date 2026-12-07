#include <iostream>
#include <string.h>
#include <algorithm>
#include <queue>
#include <vector>

using namespace std;

vector<int> crain;
vector<int> box;
vector<int> tmp_boxes;
int crain_arr[50];
int occupied[50];

int n, m, tmp, MAX, b2, MAX2, cur;

int main()
{    
	 cin >> n;
	 for(int i=0; i<n; i++)
	 {
	 cin >> tmp;
	 crain_arr[i] = tmp;

	 if(tmp > MAX)
	 MAX = tmp;
	 crain.push_back(tmp);
	 }

	 cin >> m;
	 for(int i=0; i<m; i++)
	 {
	 cin >> tmp;
	 if(tmp > MAX2)
	 MAX2 = tmp;
	 box.push_back(tmp);
	 }

	 sort(crain.begin(), crain.end(), greater<int>()); //오름차순 정렬 (어차피 이진탐색 할거니까)
	 sort(box.begin(), box.end());

	 int c1, b1;
	 int cnt = 0;

	 if(MAX2 > MAX)
	 {
	 cout << -1;
	 return 0;
	 }

	 while(!box.empty())//가장 바깥 while => 모든 box가 실릴 때까지 반복. vector 삭제 해봤자 최대 10000번이니까 10000(N) * 10000 -> 가능
	 //crain 1개로 모든 box를 나른다고 가정하면(최악 case) 10000번.
	 {
// 크레인을 정렬 순서대로 순회하면서 한 크레인당 실을 수 있는 가장 무거운 box를 싣기. 이미 실린 박스는 따로 표시.
// 그럼 50*10000. 
// 모든 크레인 순회 완료 -> 한 사이클. cnt += 1 
// 크레인을 삭제하는 연산 같은건 필요 없다. 이미 실은 박스에 대해서는? 
// 최악의 경우 가정했을 때 10000번이라면 10000 * 50 * 10000?? 
// box를 n번 순회하지말고 binary_search로 찾기. 그리고 찾았으면 삭제까지???
	 for(int i=0; i<n; i++) //반복문 끝나는게 배에 싣는 cycle 1회.
	 {
	 cur = crain[i];
	 //lower_bound 한 결괏값에서 한 칸 앞으로 이동하면 더 작은 값 찾을 수 있다.

//cout << "ok1\n";
	 vector<int>::iterator it = upper_bound(box.begin(), box.end(), cur)-1;

//cout << "ok2\n";
	 if(it < box.begin()) //cur이 모든 box보다 작은 경우
	 {
	 //다음 사이클로 넘어가야함.
	 break;
	 }
	 else // crain한도와 같거나 더 작은 box중 가장 큰 것을 찾았다 -> delete
	 {
	 box.erase(it);
	 }
//cout << "ok3\n";
	 }
	 cnt++;
	 }

	 cout << cnt;
}
