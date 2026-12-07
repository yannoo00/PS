#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>

using namespace std;

int n, MAX;
vector<int> huru;
int type_check[10];

int main()
{   
	 cin >> n;
	 for(int i=0; i<n; i++)
	 {
	 int tmp;
	 cin >> tmp;
	 huru.push_back(tmp);
	 
	 if(type_check[tmp]==0)
	 type_check[tmp]++;
	 }

	 for(int i=1; i<=9; i++)
	 {
	 if(type_check[i] == 0) continue;
	 for(int j=1; j<=9; j++)
	 {
	 if( type_check[j]==0 ) continue;

	 //최대 9C2로 두 종류의 과일을 선택하는 반복문
	 //i, j가 각각 선택된 과일 종류
	 int cnt = 0;
	 for(int k=0; k<n; k++) //배열 순회하면서 선택된 종류로 만들 수 있는 최대 길이 구하기
	 {
	 int cur_type = huru[k];
	 if(cur_type==i || cur_type==j)
	 {
	 cnt++;
	 if(MAX < cnt)
	 MAX = cnt;
	 }
	 else
	 {
	 cnt = 0;
	 }
	 }
	 }
	 }
	 cout << MAX;
}
