#include <iostream>
#include <string.h>
#include <queue>
#include <algorithm>
#include <vector>

using namespace std;
typedef pair<int, long long> pil;

int n;
long long tree[400000];
long long arr[100001];

vector<pil> lazy[400000]; // {몇 번째 쿼리인지, 수정해야하는 값}
vector<pil> query;

bool comp(const pil& a, const pil& b)
{
	 return a.first < b.first;
}

/* arr 기반으로 합 트리를 만든다
*/
void BuildTree(int node, int l, int r)
{
	 if(l == r)
	 {
	 tree[node]  = arr[l];
	 return;
	 }
	 
	 int mid = (l+r)/2;
	 int lc = node*2;
	 int rc  = lc+1;
	 
	 BuildTree(lc, l, mid);
	 BuildTree(rc, mid+1, r);

	 tree[node] = tree[lc]+tree[rc];
}

/* arr[target]을 포함하는 노드라면 diff 만큼 더한다 
tree값은 갱신하지 않고 lazy 값만 넣어준다.
*/
void Update(int node, int l, int r, int target, int diff, int k)
{
	 if(target < l || r < target) return;

	 if(l == target && r == target)
	 {
	 if(lazy[node].empty())
	 {
	 lazy[node].push_back({k, diff});
	 }
	 else
	 {
	 lazy[node].push_back({k, diff+lazy[node].back().second}); //이전까지의 명령 값에 + diff 한 값을 최종적으로 적용해야 한다
	 }

	 return;
	 }

	 int mid = (l+r)/2;
	 int lc = node*2;
	 int rc = lc +1;
	 Update(lc, l, mid, target, diff, k);
	 Update(rc, mid+1, r, target, diff, k);

	 //부모 노드라고 해도 diff 만큼만 수정하면 됨
	 if(lazy[node].empty())
	 {
	 lazy[node].push_back({k, diff});
	 }
	 else
	 {
	 lazy[node].push_back({k, diff + lazy[node].back().second});
	 }
}

/* target을 k번 query까지의 수정사항을 적용했을 때 targetL~targetR 구간 합을 구한다
*/
long long getSum(int node, int l, int r, int targetL, int targetR, int k)
{
	 if(targetR < l || r < targetL) return 0;

	 if(targetL <= l && r <= targetR) //구간에 완전히 포함되면 lazy값을 반영해서 바로 return 때려준다
	 {
	 if(lazy[node].empty()) return tree[node]; //이 위치로 쿼리가 들어온 적이 없다.

	 //upperbound 후 하나 빼면 우리가 찾는 위치. 근데 하나 빼려면 begin이 아니어야 함.
	 auto iter = upper_bound(lazy[node].begin(), lazy[node].end(), make_pair(k, 987654321), comp);
	 
	 if(iter==lazy[node].begin()) return tree[node]; //k번째 이후로만 쿼리가 들어왔다.

	 else
	 {
	 iter--; //우리가 찾는 위치
	 int idx = iter - lazy[node].begin();
	 return tree[node] + lazy[node][idx].second; //tree기존 합에, k번째 쿼리까지 고려했을 때 수정해야하는 값 더해준다
	 }
	 }
	 
	 int mid=(l+r)/2;
	 int lc = node*2;
	 int rc = lc+1;
	 long long ret = getSum(lc, l, mid, targetL, targetR, k) + getSum(rc, mid+1, r, targetL, targetR, k);
//cout << l <<"~"<<r <<" return " << ret << endl;
	 return ret;
}

int main()
{  
	 ios::sync_with_stdio(false);
	 cin.tie(nullptr);

	 cin >> n;
	 for(int i=1; i<=n; ++i)
	 {
	 cin >> arr[i];
	 }
	 BuildTree(1, 1, n);

	 int m, type, a, b, c;
	 int cnt = 0;
	 cin >> m;
	 for(int i=0; i<m; ++i)
	 {
	 cin >> type;
	 if(type ==1 )
	 {
	 cnt++;
	 cin >> a >> b; // arr[a]의 값을 b로 수정

	 int diff = b - arr[a];
	 arr[a] = b;             //어차피 arr에 직접 접근하진 않음. 수정해야하는 차이만 필요

	 Update(1, 1, n, a, diff, cnt); //몇 번째 쿼리인지 함께 전달
	 }
	 else
	 {
	 cin >> a >> b >> c;  //a번째 쿼리까지 적용되었을 때 b~c의 합을 구한다

	 cout << getSum(1, 1, n, b, c, a) <<"\n";
	 }
	 }

	 return 0;
}
