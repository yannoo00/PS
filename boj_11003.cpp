#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <queue>
#include <deque>

using namespace std;

int n, l;
int MIN = 1987654321;
int arr[5000001];
//int tree[10000000]; //인덱스트리 사용 못함 (메모리)
deque<int> deq;
priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq; //오름차순

int main()
{
	 cin.tie(NULL);
	 ios::sync_with_stdio(false);

	 cin >> n >> l; //크기 l의 구간에서 최솟값 찾기

	 for(int i=1; i<=n; i++)
	 {
	 cin >> arr[i];

	 pq.push({arr[i], i}); //값, 인덱스

	 if(i-l+1 <= 1) //아직 l만큼 덱에 없거나 딱 l-1만큼 있을 떄
	 {
	 MIN = min(MIN, arr[i]);
	 cout << MIN << " ";
	 }
	 else //이미 l만큼 있어서 l+1이 되었을 때
	 {
	 //pq에 인덱스랑 같이 넣어서 인덱스가 이미 지나간 범위면 그냥 pop해버리면 -> 한 element당 한 번 push되므로 n번만 반복?
	 //안 지나간 index가 맨 위에 있다면 그게 그냥 MIN값
	 int val, idx;
	 while(true)
	 {
	 val = pq.top().first;
	 idx = pq.top().second;

	 if(idx<i-l+1)
	 {
	 pq.pop();
	 }
	 else
	 {
	 break;
	 }
	 }
	 MIN = val;
	 cout << MIN <<" ";
	 }
	 }

}
