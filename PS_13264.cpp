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

string s;

int suffixArray [100000];
vector<int> group (100000);
vector<int> new_group (100000);

int main(void)
{   
	 cin >> s;

	 int len = s.length();
	 for(int i=0; i<len; ++i)
	 {
	 suffixArray[i] = i;
	 group[i] = s[i]; //ascii 값 = rank로 주기
	 }

	 for(int t=1; t<len; t<<=1)
	 {
	 auto cmp = [&](int i, int j)
	 {
	 //i+t, j+t가 범위를 안넘는지 어떻게 보장?
	 return group[i] < group[j] || (group[i] == group[j] && group[i+t] < group[j+t]);
	 };

	 sort(suffixArray, suffixArray+len, cmp);

	 new_group[suffixArray[0]] = 1;
	 for(int i=1; i<len; ++i)
	 {
	 new_group[suffixArray[i]] = new_group[suffixArray[i-1]] + cmp(suffixArray[i-1], suffixArray[i]);
	 }
	 group = new_group;
	 }

	 for(int i=0; i<len; ++i)
	 {
	 cout << suffixArray[i] <<"\n";
	 }
}
