//5094 moo
#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>
#include <map>

using namespace std;

int n;

vector<int> v1;
vector<int> v2;
vector<int> LIS;

int arr[100001];

map<int, int> m;

int main()
{   
	 cin >> n;
	 for(int i=0; i<n; i++)
	 {
	 int tmp;
	 cin >> tmp;
	 v1.push_back(tmp);
	 }
	 for(int i=0; i<n; i++)
	 {
	 int tmp;
	 cin >> tmp;
	 v2.push_back(tmp);
	 }

	 for(int i=0; i<n; i++)
	 {
	 m[v1[i]] = i+1;
	 }

	 for(int i=0; i<n; i++)
	 {
	 arr[i] = m[v2[i]];
//cout<<arr[i]<<" ";
	 }
	 //이제 arr에서 LIS를 찾으면 됨

	 LIS.push_back(arr[0]);
	 for(int i=1; i<n; i++)
	 {
	 if(arr[i] > LIS[LIS.size()-1])
	 {
	 LIS.push_back(arr[i]);
	 }
	 else
	 {
	 int idx = lower_bound(LIS.begin(), LIS.end(), arr[i]) - LIS.begin();
	 LIS[idx] = arr[i];
	 }
	 }
	 cout << LIS.size();
}
