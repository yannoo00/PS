#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>
#include <string>
#include <deque>
#include <stack>
#include <cmath>

using namespace std;

int n, m, k;

long long tree[4000000]; //구간 합 트리
long long lazy[4000000]; //계산할 값 저장
long long arr[1000001]; //원본 값

long long BuildTree(int node, int l, int r)
{
	 if(l==r)
	 {
	 return tree[node] = arr[l];
	 }

	 int lc = node*2;
	 int rc = lc+1;
	 int mid = (l+r)/2;

	 return tree[node] = BuildTree(lc, l, mid) + BuildTree(rc, mid+1, r);
}

void UpdateLazy(int node, long long l, long long r)
{
	 if(lazy[node])
	 {
	 tree[node] += lazy[node]*(r-l+1);
	 if(l!=r)
	 {
	 int lc = node*2;
	 int rc = lc+1;
	 lazy[lc] += lazy[node];
	 lazy[rc] += lazy[node];
	 }

	 lazy[node] = 0;
	 }
}

void UpdateRange(int node, long long l, long long r, int targetL, int targetR, long long val)
{
	 UpdateLazy(node, l, r);
	 
	 if(targetR < l || r < targetL) return;

	 if(targetL <= l && r <= targetR)
	 {
	 tree[node] += val*(r-l+1);
	 if(l!=r)
	 {
	 int lc = node*2;
	 int rc = lc+1;
	 lazy[lc] += val;
	 lazy[rc] += val;
	 }
	 return;
	 }

	 int lc = node*2;
	 int rc = lc+1;
	 int mid= (l+r)/2;
	 
	 UpdateRange(lc, l, mid, targetL, targetR, val);
	 UpdateRange(rc, mid+1, r, targetL, targetR, val);

	 tree[node] = tree[lc] + tree[rc];
}

long long getSum(int node, int l, int r, int targetL, int targetR)
{
	 UpdateLazy(node, l, r);

	 if( targetR < l || r < targetL) return 0;

	 if(targetL <= l && r <= targetR)
	 {
	 return tree[node];
	 }

	 int lc = node*2;
	 int rc = lc+1;
	 int mid = (l+r)/2;

	 return getSum(lc, l, mid, targetL, targetR) + getSum(rc, mid+1, r, targetL, targetR);
}

int main()
{   
	 ios::sync_with_stdio(false);
	 cin.tie(nullptr);

	 cin >> n >> m >> k;
	 for(int i=1; i<=n; ++i)
	 {
	 cin >> arr[i];
	 }

	 BuildTree(1, 1, n);

	 long long a, b, c, d;
	 for(int i=0; i<m+k; ++i)
	 {
	 cin >> a >> b >> c;
	 if(a == 1)
	 {
	 cin >> d;
	 UpdateRange(1, 1, n, b, c, d);
	 }
	 else
	 {
	 cout << getSum(1, 1, n, b, c) <<"\n";
	 }
	 }

	return 0;
}
