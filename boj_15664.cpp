#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <cmath>
#include <algorithm>
#include <set>

using namespace std;

int n, m;
int arr[8];
vector<int> cand;
set<int> s;

void Recursion(int idx, int depth)
{
	 if(depth == m)
	 {
	 int c=0;
	 int k=1;
	 for(int i=m-1; i>=0; i--)
	 {
	 c += cand[i] * k;
	 k*=10;
	 }

	 if( s.insert(c).second )
	 {
	 for(int i=0; i<m; i++) cout << cand[i] << " ";
	 cout << "\n";
	 }

	 return;
	 }

	 for(int i=idx+1; i<n; i++)
	 {
	 cand.push_back(arr[i]);
	 Recursion(i, depth+1);
	 cand.pop_back();
	 }
}

int main()
{
	 cin.tie(NULL);
	 ios::sync_with_stdio(false);

	 cin >> n >> m;

	 for(int i=0; i<n; i++)
	 {
	 cin >> arr[i];
	 }

	 sort(arr, arr+n);

	 Recursion(-1, 0);

}
