#include <iostream>
#include <string.h>
#include <vector>
#include <queue>

using namespace std;

int n, m;
long long arr[100001];
long long tree[400000];
long long lazy[400000];

/* sum tree를 만든다
*/
void BuildTree(int node, int l, int r)
{
	 if(l==r)
	 {
	 tree[node] = arr[l];
	 return;
	 }

	 int mid = (l+r)/2;
	 BuildTree(node*2, l, mid);
	 BuildTree(node*2+1, mid+1, r);

	 tree[node] = tree[node*2] + tree[node*2+1];
}

void UpdateLazy(int node, int l, int r)
{
	 if(lazy[node])
	 {
	 tree[node] += lazy[node] * (r-l+1);
	 if(l!=r)
	 {
	 lazy[node*2] += lazy[node];
	 lazy[node*2+1] += lazy[node];
	 }
	 lazy[node] = 0;
	 }
}

void UpdateRange(int node, int l, int r, int targetL, int targetR, long long val)
{
	 UpdateLazy(node, l, r);

	 if(targetR < l || r < targetL) return;

	 if(targetL <= l && r <= targetR) //완전히 포함되는 경우
	 {
	 tree[node] += val * (r-l+1);
	 if(l!=r)
	 {
	 lazy[node*2] += val;
	 lazy[node*2+1] += val;
	 }
	 return;
	 }

	 // 걸치는 경우
	 int mid= (l+r)/2;
	 UpdateRange(node*2, l, mid, targetL, targetR, val);
	 UpdateRange(node*2+1, mid+1, r, targetL, targetR, val);

	 tree[node] = tree[node*2] + tree[node*2+1];
	 
}

/* targetL ~ targetR 의 합을 구한다
*/
long long getVal(int node, int l, int r, int targetL, int targetR)
{
	 UpdateLazy(node, l, r);

	 if(r < targetL || targetR < l) return 0;

	 if(targetL <= l && r <= targetR)
	 {
	 return tree[node];
	 }

	 int mid = (l+r)/2;
	 return tree[node] = getVal(node*2, l, mid, targetL, targetR) + getVal(node*2+1, mid+1, r, targetL, targetR);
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

	 cin >> m;
	 long long query, i, j, k, x;

	 for(int q=0; q<m; ++q)
	 {
	 cin >> query;

	 if(query == 1) //구간 update
	 {
	 cin >> i >> j >> k;
	 UpdateRange(1, 1, n, i, j, k);
	 }
	 else //get
	 {
	 cin >> x;
	 cout << getVal(1, 1, n, x, x) << "\n";
	 }
	 }

}
