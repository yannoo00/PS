#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

int g, p;
int airplane[100001];
int tree[300001];

int BuildTree(int l, int r, int idx)
{
	 if(l == r)
	 {
	 return tree[idx] = r; // 인덱스 트리에 들어갈 값은 구간에서 이용가능한 게이트넘버 중 최대.
	 }
	 else
	 {
	 int mid = (l+r)/2;
	 return tree[idx] = max(BuildTree(l, mid, idx*2), BuildTree(mid+1, r, idx*2+1));
	 }
}

int getMax(int l, int r, int idx, int targetL, int targetR)
{
	 if(targetR < l || r < targetL) return 0;
	 
	 else if(targetL <= l && r <= targetR) return tree[idx];

	 else
	 {
	 int mid = (l+r)/2;
	 return max(getMax(l, mid, idx*2, targetL, targetR), getMax(mid+1, r, idx*2+1, targetL, targetR));
	 }

}

int Update(int l, int r, int idx, int targetIdx, int value)
{
	 if(targetIdx < l || r < targetIdx) return tree[idx];
	 else if(l == targetIdx && r == targetIdx)
	 {
	 return tree[idx] = value;
	 }
	 else
	 {
	 int mid = (l+r)/2;
	 return tree[idx] = max(Update(l, mid, idx*2, targetIdx, value), Update(mid+1, r, idx*2+1, targetIdx, value));
	 }
}

int main()
{
	 cin >> g >> p;
	 for(int i=1; i<=p; i++)
	 {
	 cin >> airplane[i]; //i번 비행기는 1~airplane[i]번 게이트 중 하나에 영구적 도킹
	 }
	 
	 BuildTree(1, g, 1);

	 //1. 1부터 순서대로, airplane[i] 이하의 이용 가능한 게이트 중 가장 큰 번호의 게이트를 0으로 만든다.
	 //2. 만일 위의 게이트를 찾는 과정에서 0을 return 받는 경우 종료한다.
	 for(int i=1; i<=p; i++)
	 {
	 int MAX = airplane[i];
	 int target = getMax(1, g, 1, 1, MAX);

//cout << "MAX:" << MAX <<" target:" << target << endl;        

	 if(target == 0)
	 {
	 cout << i-1;
	 return 0;
	 }

	 Update(1, g, 1, target, 0);
//for(int i=1; i<g*2; i++) cout << tree[i] <<" ";
//cout<<endl;        
	 }
	 cout << p;
}
