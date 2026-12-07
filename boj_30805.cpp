#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>
#include <stack>
#include <iomanip>

using namespace std;

int n, m, temp, idx2;
int a[101];
int b[101];
vector<int> vectorA;
vector<int> vectorB;
vector<int> ans;

void Recursion(int idx_a, int idx_b)
{
	 int MAX = 0;
	 int new_idx_a(0);
	 int new_idx_b(0);
	 for(int i=idx_a; i<n; i++)
	 {
	 if(vectorA[i] > MAX)
	 {
	 for(int j=idx_b; j<m; j++)
	 {
	 if(vectorB[j] == vectorA[i])
	 {
	 MAX = vectorB[j];
	 new_idx_a = i+1;
	 new_idx_b = j+1;
	 break;
	 }
	 }
	 }
	 }
	 if(MAX>0)
	 {
	 ans.push_back(MAX);
	 Recursion(new_idx_a, new_idx_b);
	 }
}

int main(void)
{   
	 cin >> n;
	 for(int i=0; i<n; i++)
	 {
	 cin >> temp;
	 a[temp] = 1;

	 vectorA.push_back(temp);
	 }

	 cin >> m;
	 for(int i=0; i<m; i++)
	 {
	 cin >> temp;
	 b[temp] = 1;

	 vectorB.push_back(temp);
	 }

	 int commonMax (0);
	 for(int i=100; i>=1; i--)
	 {
	 if(a[i] && b[i])
	 {
	 commonMax = i;
	 ans.push_back(i);
	 break;
	 }
	 }
	 if(!commonMax)
	 {
	 cout << 0;
	 return 0;
	 }

	 int idx (0);
	 for(int i=0; i<n; i++)
	 {
	 if(vectorA[i] == commonMax)
	 {
	 idx = i+1;
	 break;
	 }
	 }
	 for(int i=0; i<m; i++)
	 {
	 if(vectorB[i] == commonMax)
	 {
	 idx2 = i+1;
	 break;
	 }
	 }

	 Recursion(idx, idx2);

	 int len = ans.size();
	 cout << len << endl;
	 for(int i=0; i<len; i++) cout << ans[i] <<" ";
}
